---
name: survivor-zombie-reactions
description: Trace and change SurvivorDemo zombie encounter states, item damage, hit reactions, fire panic, recovery, and pursuit. Use for gameplay and replication questions about BP_Zombie. For visual assembly or wardrobe use survivor-metahuman-zombies.
---

# Zombie encounters and damage

Start at `/Game/Survivor/Zombies/BP_Zombie` and check the placed gameplay child for overrides. Inspect the server event that receives the hit, the state writer, and the presentation graph together. The visible MetaHuman follows the character mesh. Check both meshes if the capsule moves correctly but the visible body slides.

## EncounterState

Read `EnterState`, `OnRep_EncounterState`, `PresentLegFall` and `ShowGroundPose` together. Some branches take over presentation before the usual animation switch. Check connected Blueprint pins if a graph export drops branches.

| Value | Meaning and entry points |
| --- | --- |
| -30 | Rush tackle pair. Check TryRushTackle, PresentRushTackle and FinishRushTackle. |
| -2 / -1 | Ragdoll / animated dying. PlayAlternateDeath controls physics and corpse rest. |
| 0 | Idle or clue scan. Also used during fire panic. Check PlayClueOrIdle and BurnMotionState. |
| 1 / 3 | Chase / patrol. PlaySpawnRun selects sprint, turn or gait via CanSprintAfterPlayer. UpdateFastChaseSpeed sets movement speed. |
| 2 | Standing swipe. BeginStrike and ResolveStrike control contact and recovery. |
| 4 / 9 | Paired bite / turn into grab. Check StrikeVictim, StageBite, escape and release together. |
| 5 / 8 | Death / lead-in to death. EventTick changes 8 to 5 at DeathPoseAt. |
| 6 / 7 | Hit reactions. State 6 can also present blast recovery through PresentBlastStand. |
| 10, 11, 12 | Dormant poses. ShowGroundPose holds the start of the corresponding rise clip. |
| 13, 14, 15 | Rising from 10, 11, 12 respectively. GetRiseClip also resolves BluntRiseKind for 14. Check RiseEnds and FinishRise. |
| 16 | Scream. ShowGroundPose plays A_ZombieScream and positional audio. Normal rise can alert neighbors through HearRiseScream. |
| 17 | Crawl. Check UpdateCrawler, HandleCrawlerPatrol and UpdateCrawlPlayRate. |
| 18 / 19 | Right / left ground swat. Check StartCrawlerAttack. |
| 20 / 21 | Ground bite / paired ankle bite. Check PlayAnklePair, UpdateAnklePair and escape timing. |
| 22 | Fall. Distinguish temporary blunt knockdown from leg loss with BluntFallUntil and limb flags. Check TickLegFall. |

Barrier traversal, blast physics, finisher pairs, limb loss, and fire also have their own flags and clocks. Hurdle route numbers belong to a separate system. Check HurdleOwnsSteering before changing chase movement.

For an ordinary get-up, inspect the authority tick through BlockFireActions even when BurnMotionState is zero. During the final 0.65 seconds of states 13 through 16 it calls FacePoint while normal rise timing continues. Test a zombie facing away from the survivor. A running turn requires velocity and can start too late to correct the first step.

## Follow the damage source

- **Firearm hits** enter EventPointDamage. Check ReadSeverWeapon, TryChestWound, TryPointHeadBulletHole, ProcessSeverHit and HandleCorpseImpact. MarkFirearmHit passes the shooter's PublicShotSerial to CountFirearmHit. It filters duplicate shots, diverts grounded hits through HandleGroundHit and alternates flinches after qualifying hits. Check NextHitTime and AttackEnds for interrupted attacks.
- **Melee** gets first refusal through ReceiveSurvivorMelee and BP_MeleeDamageType. A handled hit must not also take the firearm path. Check RegisterStandingAxeHit and AxeExecutionPhase for axe interactions. Katana, axe and chainsaw can route to ProcessSeverHit. HandleBluntMelee counts bat and pipe hits toward a fall at three and sledgehammer hits at two. Check PushGroundedBluntHit for a repeat hit and the finisher-specific graphs for paired actions.
- **Grenade impacts** enter ReceiveGrenadeImpact. Inspect SurviveGrenadeFall before tracing the other branches. Follow OnRep_GrenadeFallVelocity, EndGrenadeFall, PresentBlastStand and FinishGrenadeRise for a surviving zombie.
- **Blast poses** share ControlBlastPose by convention on BP_Zombie and BP_SurvivorInteractionCharacter. Each uses its own spine and thigh names. Keep the mesh component aligned with the capsule while the bones simulate and blend into recovery. Restore the default constraint profile and physics transform mode in RestoreBlastMesh or FinishBlastPhysics. Check head height relative to the hips and mesh rotation through the whole transition on server and client.
- **Floor fire** calls ReceiveFloorHeat. ScorchUntil renews on contact. This function starts the reaction and refreshes the visual timer. Verify health changes separately at the calling effect. BeginHeatReaction excludes death, crawl and fall states. A prone zombie finishes its rise before the flail.
- **Gunshots** use BP_SurvivorInteractionCharacter.AlertZombiesToShot on the server. The legacy GunHearingRadius of 2200 maps to 4000 cm before ShotSoundScale applies. HearGunshot calls RememberNoise. Check LastNoisePosition and NoiseMemoryUntil with zombies inside and outside the scaled range and a wall blocking sight.
- **Pipe bomb** uses BP_ThrownPipeBomb under Items/Throwables/PipeBomb. CallInfected assigns LureTarget within 4000 cm. FollowLure runs from BlockFireActions and uses WalkTowardClue for local steering beyond 500 cm. Test obstacle clearance separately from hearing. Check LureNextSwing when testing a blocked crowd. Burst clears its own lure references and routes zombie damage through ReceiveGrenadeImpact. Test at least one zombie through recovery. Verify HitSurvivors and FinishKnockdowns on the thrower and a second player, checking both recovery and the downed state after ragdoll.
- **Shared outcomes** depend on ZombieHealth, the hit bone, lost limb flags and the gameplay subclass. Inspect TrySkinHeadReaction on Ashen variants. StartLegLoss, BeginRandomZombieDeath and HandleCorpseImpact cover different outcomes. Verify that a pending recovery cannot restart pursuit after death.

## Fire timing and chase checks

When fire catches a prone zombie, PlayFireResponse selects A_ZombieFireRise_01 through _03 for states 13 through 15. These two-second clips start the flailing during the rise. Keep their duration in sync with BeginHeatReaction and leave ordinary GetRiseClip timing independent.

BurnMotionState is replicated independently. Phase 0 is inactive, 1 waits for the rise, 2 plays the four-second A_ZombieFireFlail once, 3 is an optional 2.8-second scream, and 4 requests pursuit until chase ends. RestoreBurnMotion rolls RiseScreamChance on the server unless QuietRise is set. BlockFireActions holds movement and turns toward a survivor in the final 0.65 seconds. RestoreBurnMotion reacquires the target and aligns yaw before entering chase. HasSprintLimbs gates the sprint.

In multiplayer PIE compare phase and encounter state on both peers. Test standing and prone actors facing away, force the scream chance to zero and one on test actors, then check a limb-loss or interrupted case. Compare horizontal velocity to actor forward on the first moving frame. Check the driver's hips relative to the capsule to distinguish animation displacement from steering. Remove test actors and retain class defaults.
