# Blackpine Parish back carry

## Adjustment

In BP_SurvivorInteractionCharacter, open Class Defaults → Back Carry. StowBare and StowDaypack are independent sets of offsets on the named character holsters. StowRidgeway, StowDune, StowFrost, StowK17 and StowRaven follow the same convention. FitStowedVisual only changes the relative transform when both the displayed model and the current holster match. Grip and sidearm sockets remain untouched.

StowModels defines the order below. StowBare uses the row index. The other arrays and StowMounts use twice the row index for primary and the next element for secondary. Keep StowPacks in Daypack, Ridgeway, Dune, Frost, K17, Raven order. The item and inventory rules are unchanged.

| Index | Model | Previous fit issue | Correction |
| --- | --- | --- | --- |
| 0 | AR4 | Shared rifle offset ignored pack depth | Fit the +X model including its visible magazine to each surface |
| 1 | KA47 | Same mount as AR4 despite a different pivot and length | Independent longitudinal center and depth for the longer +X mesh |
| 2 | Shotgun | Separate axis and a high stock in the second lane | Center the −Y mesh and compensate for its pivot in both lanes |
| 3 | TR15 | Equipped mesh differs from the pickup model | Use the equipped +Y geometry and its own mount |
| 4 | Herrington | The long axis is tilted inside the mesh | Compensate the approximately 18° local tilt before placing the diagonal |
| 5 | Kar98 | Asymmetric +X span gave a high end and long overhang | Center the actual span on each mount |
| 6 | Mk14EBR | A hidden root carries visible child geometry | Fit the assembled body and magazine in root space |
| 7 | MX68 | Wide asymmetric child mesh can stand away from the surface | Turn the projecting side outward and shift the primary position toward the pack |

Pistol and Revolver use side holsters. DA_EquipmentTestLongGun is a cube fixture. None is a playable back-stowed model.

## Two-player PIE verification

P and S denote primary and secondary. Each check combines the live socket and transform on both peers, a sampled clearance and direction check, and review of a paired rear and side capture on the listen server. Bare secondary is unavailable. The eight pairings per pack rotate the secondary model by two rows.

| Model | Bare P | Day P | Day S | Ridgeway P | Ridgeway S | Dune P | Dune S | Frost P | Frost S | K17 P | K17 S | Raven P | Raven S |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| AR4 | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| KA47 | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| Shotgun | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| TR15 | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| Herrington | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| Kar98 | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| Mk14EBR | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| MX68 | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |

The observed long axes pointed down 43.9–44.9° from horizontal. The reference check uses the visible model vertices against a projected rear surface sampled at 0.5 cm with a 1 cm neighborhood. The minimum estimated gap was 0.34 cm on packs and 0.55 cm on the bare mannequin. This does not bound every animated pose or attachment combination.

To reproduce, run two-player listen-server PIE in Lvl_BlackpineParish. Have the guest hold Interact on a placed pack, equip a pair, then switch to a sidearm. Inspect the guest from behind and from the side on the host. Repeat with each pack and drop the last one for primary-only stow. Test look, turn and movement. The movement sample used Raven with AR4 and KA47 plus additional optic, muzzle and grip visuals on AR4.

Local captures and measurements for this run are in Saved/CarryFit/Review.html and Saved/CarryFit/Checks.csv. These are local test artifacts.
