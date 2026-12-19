# Phases 12 through 13.5 · Ground, water and camera

[Campaign tracker](index.html) · [Phase 11 review](../2026-12-18-Phase-11J/Review.html) · [Camera comparison](../../Phase-10/Camera/index.html)

## 18 December 2026 · Resumption

The team approved ground materials, blending, water, shorelines and coastal effects. Stop before Phase 14. Preserve the existing movement setup and building shells. Keep surfaces simple and easy to revise. The three read-only reviewers cover geography, geometry and traversal. The coordinator handles editor input and archive updates, with one Unreal Codex implementation thread.

The [Phase 11 recovery archive](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase11-2026-12-18.zip) contains 543 map packages and a manifest. All package hashes were checked before and after archiving. SHA-256 `4b57c3c79bfc59f30f72bf91d3853b1259d1d3eb992b2eaad30bf2fe56c8304b`. This is a level checkpoint and relies on the rest of the project.

The current pawn uses a 4 m camera. The Phase 10 study found that a closer centered view can hide the pine, lighthouse and other cues behind the pawn. Check the P02 shore slope, the station dish and the garden stair turns. The colleague's precise camera setup remains unconfirmed. If pursued later, keep the distance control independent of the perspective control. No change to either setting in these phases.


## 2026-12-18 09:24 -05:00 · 12.A · Baseline

The map has 28.27 km of ground-to-road edges. The fork study placed all 119 crossing centers within 4.56 cm of the mesh edge.

Verified the prior package hashes, clean 503-actor world and current overhead camera. The 68 terrain meshes have no UVs. The road material alone has 17 uses, so the pilot uses world coordinates and actor-local overrides. The 128 m study spans E960–1088 and S1392–1520. The candidate palette is project-owned. No Fab package was adopted. [Explore the road study](../../../../Saved/island-graybox/Review/12.A/r1/Study.html).

[Evidence](../../../../Saved/island-graybox/Review/12.A/r1/Review.md)

## 2026-12-18 09:33 -05:00 · 12.B · Ground pilot

The fork held its shape but looked too dark. The temporary trial was removed. The full pass will use lighter asphalt and a softer shoulder.

Fourteen pairs of [matched views](../../../../Saved/island-graybox/Review/12.B/r1/Compare.html) included three identical outside controls. The approaching road median brightness was only 9.22 on a 255-point scale. The three retained pilot assets have no level bindings. The 543 earlier packages are intact. The mainland and adjacent ledges will share a color field to avoid mismatched edges.

[Evidence](../../../../Saved/island-graybox/Review/12.B/r1/Review.md)

## 2026-12-18 · 12.C · Mainland

The mainland now separates olive woods, earth, slate, pale sand and faded asphalt. The fork approach brightness rose from 9.22 to 61.8. One clamped, streamed 4,096 × 2,048 color field draws on the five previous vegetation surveys, measured road and beach edges and the actual landforms. It uses no vendor content. [Compare the stages](../../../../Saved/island-graybox/Review/12.C/r1/Compare.html).

## 2026-12-18 09:52 -05:00 · 12.D · Roads and ledges

The terrain treatment now spans the mainland and 67 outcrop groups. The woodland rings are gone. The camera can still hide the outside drop at HighLip.

The scoped save changed 265 material bindings in 68 external packages. The first same-level reload returned empty terrain and the run stopped. Disk comparison confirmed all 204 actor, mesh and collision payloads were unchanged. The 68 component changes were limited to material references. A clean unload and reload restored all 503 actors with exact geometry and material checks across 76,230 vertices and 151,703 faces. No rollback or second save was necessary. Of the 41 matched views, 39 matched exactly. Six pixels changed across the two aerial views. Map Check reported zero errors and warnings. There were 27 shadow-cache notices and two deprecated query warnings. Review the fork tip and the downhill crest in motion.

[Evidence](../../../../Saved/island-graybox/Review/12.C/r1/Review.md)

## 2026-12-18 10:17 -05:00 · 12.E · Ground review

Phase 12 passed 553 targets over 5.98 km. The western fork and station road are open. Review the softened divider and HighLip drop before playtesting.

Both walks retained the 4 m camera. No recorded support or camera failures across 122,959 samples. All 376 terrain probes and all 249 sightline comparisons passed. At P02 the probe had a 0.667 mm reserve. The camera obscured the exact downhill HighLip mark in 315 of 315 tests, with a neighboring stone visible throughout. Peak moving frame outside capture windows was 38.06 ms. Sixteen fixed views matched exactly, and the plan changed in only 17 pixels. Clean Map Check. Five shadow clipmap notices appeared after PIE. [Player gallery](../../../../Saved/island-graybox/Review/12.E/r1/Walks.html) · [Surface comparisons](../2026-12-18-Phase-12E/Review.html) · [Verified 548-package checkpoint](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase12-2026-12-18.zip).

[Evidence](../../../../Saved/island-graybox/Review/12.E/r1/Review.md)

## 2026-12-18 10:27 -05:00 · 13.A · Water survey

All seven water surfaces matched their saved shapes and material slots. The sea, lake and reservoir remain at 0, 6 and 46 m.

The sloping brook and vertical fall need different flow directions. The fountain and reflecting pool each use slot 1 of 4. The shoreline mask follows 1,981 rock intersections and four spillway landings. It recorded zero foam at 162,064 protected structure samples. [Water inventory](../../../../Saved/island-graybox/Review/13.A/Offline-r1/Slots.csv) · [Shore statistics](../../../../Saved/island-graybox/Review/13.A/r1/ShoreStats.json).

[Evidence](../../../../Saved/island-graybox/Review/13.A/r1/Events.jsonl)

## 2026-12-18 10:32 -05:00 · 13.B · Water pilot

The revised preview separates the four falls and adds broken foam at exposed rock. The cove and docks remain sheltered.

The first trial softened the breakers into the shallows and merged the spill. The revised mask brought median breaker brightness to 132 versus 79 in shallows. The share of very dark offshore samples dropped from 26.5% to 0.98%. All 13 delayed water views changed, and both dry controls held still. The 4,096 × 2,048 BC7 mask reserves 10.67 MiB including mip levels. The 55 matched pairs include a corrected WreckCape pose. The first offshore camera lay outside the water sheet. A straight edge is still visible from land. [First preview](../../../../Saved/island-graybox/Review/13.A/r1/Compare.html) · [Revised preview](../../../../Saved/island-graybox/Review/13.A/r1/Tide/Compare.html).

[Evidence](../../../../Saved/island-graybox/Review/13.A/r1/Tide/AfterImpact.csv)

## 2026-12-18 10:34 -05:00 · 13.C · Water bodies

Seven actor packages now use the approved water materials. The reload preserved all 860 water-actor vertices, 1,450 faces, slot IDs and collision settings.

Unreal saved only the seven approved actor packages after the pilots. The complete unload and reload restored 503 actors and a clean editor. The 560-package audit matched disk. Water13 contains twelve new assets including four superseded, unbound trial assets. All materials belong to this project. The brook, falls and garden water use separate treatments, with a shared material in both garden basins. [Bindings](../../../../Saved/island-graybox/Review/13.A/r1/Tide/Proposed.csv) · [Package hashes](../../../../Saved/island-graybox/Review/13.A/r1/Tide/Manifest.csv).

[Evidence](../../../../Saved/island-graybox/Review/13.A/r1/Tide/InstallEvents.jsonl)

## 2026-12-18 10:35 -05:00 · 13.D · Water edges

The saved map shows broken surf at exposed rock, quiet docks and four distinct patches of foam below the spillway.

Unreal captured 55 views after reloading. Median brightness was 132 at the breakers and 79 in shallows. Spillway cores measured 172 to 179 against gaps of 63 to 66. All 695 evidence files matched their checksums. Map Check returned zero errors and warnings. The sea still ends at a straight edge against the black sky. Sharp rock facets and the partially obscured brook remain visible in fixed views. [Saved views](../../../../Saved/island-graybox/Review/13.A/r1/Tide/Compare.html) · [Impact samples](../../../../Saved/island-graybox/Review/13.A/r1/Tide/SavedImpact.csv).

[Evidence](../../../../Saved/island-graybox/Review/13.A/r1/Review.md)

## 2026-12-18 11:15 -05:00 · 13.E · Review and pause

Ground and water passes complete. Three shore starts reached 485 targets over 9.74 km. Review the visible sea edge, P02 camera clearance and the station descent.

The normal pawn completed 103 western targets, 254 across the bridge, quay and dam, and 128 on the reference walk. All 212,917 movement samples retained support with no recorded clipping or obstruction. The 4 m camera arm retracted 1.67 mm at the last uphill P02 hold, consistent with the measured slope and a 5.82 mm change in stopping position. Recovery was unobserved because the walk ended there. The pier shows a black gap below a projected sea horizon of about 10 to 14 pixels at 1939 × 863. The tested pier route had at least 1.74 m of lateral clearance after allowing for the capsule. The broad dam crest can hide the water at rest. The 128-target run without screenshots peaked at 36.27 ms, compared with 34.69 ms in 11.J. All 72 moving frames over 50 ms occurred near captures. The highest was 165.23 ms. Final Map Check returned zero errors and warnings. The editor returned to the overhead view, PIE off and no dirty packages. Both phases together changed 75 actor packages and added 17 owned assets. No previous map, vendor package or project setting changed. [Player gallery](../../../../Saved/island-graybox/Review/13.E/r1/Walks.html) · [Illustrated review](../2026-12-18-Phase-13E/Review.html) · [560-package checkpoint](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13-2026-12-18.zip).

[Evidence](../../../../Saved/island-graybox/Review/13.E/r1/Review.md)

## 18 December 2026 · Phase 13.5

[Blackpine comparison](../../Blackpine-Camera/index.html)

Temporary faster travel is reserved for test sessions. Keep the normal player speed in the level.

### 13.5A · Shoulder camera

The saved shoulder camera matches Blackpine at 185 cm back, 65 cm right and 45 cm up with a 70° field of view. The GrayBox controller, 600 cm/s speed and spawn are unchanged.

### 13.5B · Scale

Ten house shells span 14–25 m in length and 8–12 m in depth. The admissions drive measures 48 m across. Keep the current scale and check silhouettes from the road.

### 13.5C · Sightlines

At 136 earlier poses, 1,678 of 2,057 previously framed samples fit the shoulder camera. Preserve the partial wreck view at the fork and the stronger view from the apron.

### 13.5D · Route clearance

Of the 1,678 samples in frame, 600 reached the subject, 131 hit cover first and 947 met another surface. The shoulder by the station bend still needs a live descent check.

### 13.5E · Sea horizon

An offshore water surface now fills the gaps beside the cliffs. After reloading, the gap at the pier measured 0.23 px, down from 13.23 px. The new surface has no collision and leaves the playable shore unchanged.

### 13.5F · Final review

All 842 targets passed over 10.47 km of PIE travel. The west route covered 2.07 km, the campus route 4.29 km and the station route 4.11 km. The fresh spawn and all four exits confirmed 600 cm/s. Review the drop on the station bend and the clock from the terrace.

[Interactive review](../2026-12-18-Phase-13.5F/Review.html) · [All 179 player views](../../../../Saved/island-graybox/Review/13.5F/r1/Walks.html) · [36 coast comparisons](../../../../Saved/island-graybox/Review/13.5E/r1/Compare.html) · [Checkpoint](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13.5-2026-12-18.zip)

**What changed.** The level `/Game/IslandGraybox/Maps/Lvl_GrayBox` uses local copies of the ThirdPerson pawn and game mode under `Camera135`. The new `Water13/Horizon135/M_Offshore` material and one external actor extend the ocean outside the playable 3 × 2 km area. No change to the partner map, movement defaults, original assets, road layout, buildings or foliage. Changes to the source pawn graphs will need separate review in these copies.

**Sightlines to review.** The wreck is visible in part from the west fork and opens up at the apron. The trees hide the bridge until the approach. The spillway and asylum then share a sightline from the bridge. The station junction gives a view back to the stacks and a glimpse of the dish between trees. Retain those openings when testing denser cover.

- On the upper station bend, adjacent ground was visible about 24 m ahead. The exact edge was visible at none of five uphill test points and two of six downhill points. Test how soon a new player recognizes the drop. Keep the shoulder open until then.
- The terrace shows the clock dial with an upward turn. A closer look at the tower picks up the wall and arch only. Review scale in motion before resizing. The dark admissions recess marks the limit of the walk. Revisit the silhouette on the return during lighting.
- High aerial views show water behind the northern ridge. Two 65 m oblique views retain about 2.3 px of gap. The sky is still black. Atmospheric effects and lighting remain for a later phase.

**Verification.** Three fresh shore walks recorded 226,167 route samples and 177 views, followed by a stationary start with two views. No missed footing, camera contact, blocked pawn or spring correction was recorded. The +8° uphill and +15° dish holds and releases stayed stable. The boosted speed cap applied for 686 m across 20 clear transfers. With deceleration, 739 m exceeded 6 m/s. Movement returned to normal at least 14.2 m before each target. Every photo used the regular speed cap. Do not use these mixed-speed runs for pacing or performance estimates.

Map Check reported zero errors and warnings. The level was unloaded and reloaded in the same editor process. No packaged build, new process restart, indoor camera, interior traversal or full free-roam test was performed. The final manifest contains 564 packages and matches the reloaded map. The checkpoint covers those packages and their manifest only. Phase 14 awaits team review.

## 18 December 2026 · Phase 13.5G · Investigation flight

A 15.2 m twin prop replaces the 74 m transport. All 94 checkpoints passed on the 1.33 km walk at normal speed. The aircraft becomes recognizable near the last grove.

[Player views](../2026-12-18-Phase-13.5G/Review.html) · [Checkpoint](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13.5G-2026-12-18.zip)

A small utility aircraft fits the investigating party. The high wing spans 19.7 m and the tail rises 5.08 m. Both engines and the damaged outboard wing remain recognizable in the clearing. The earlier fork shots and the Phase 09 fuselage setback refer to the larger transport. The meeting point at P01 stays about 37 m from the wreck center. Review how players find the turn before adding foliage.

Reopened the level and verified the four changed external actors and 560 unchanged packages. The former outboard wing and nose locations now trace to ground. The shore walk reached the east apron, crossed in front of the propellers, passed the western meeting point and first coast turn, then returned around the broken wing and tail. Across 30,451 samples the pawn stayed grounded without camera contact, obstruction or spring-arm correction. The aircraft is an exterior graybox. The wider campaign routes were not rerun. Phase 14 remains paused.
