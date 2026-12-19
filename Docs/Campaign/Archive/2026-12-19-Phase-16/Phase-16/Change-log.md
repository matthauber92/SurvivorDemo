# Phase 16 · World optimization and west shore

[Campaign tracker](../index.html#regional) · [Phase 15 performance](../../../Performance/index.html) · [Walk comparison](../../../Archive/2026-12-18-Phase-15/Review.html)

The accepted baseline is the 742-package checkpoint on island-environment at b61116ffb, including local work beyond that commit. Scope ends on dry ground. The research vessel and caves are deferred. No gameplay or global settings changes.

## Controls

The normal shoulder camera uses a 70° field of view, 185 cm arm and 600 cm/s cap. Compare the 784-target walk separately from the 94-target benchmark. Phase 15 moving wall p95 was 9.034 and 9.048 ms respectively. A separate 1440p shore sample at quality 2 averaged 98 FPS at 87% and 84.3 FPS at 100% scale. Test goals are 100–120 FPS without gameplay, no moving hitches over 50 ms, at least 6 GiB of available system memory and less than 9 GiB of device VRAM. A future 60 FPS gameplay target cannot be verified by an empty level.

## 16.1 · Performance baseline

Verified · The Phase 15 checkpoint and current level agree. Preserved the original camera, player start and metrics.

[Baseline](../../../../../Saved/island-graybox/Review/16.1/r1/Baseline.json) · [Live controls](../../../../../Saved/island-graybox/Review/16.1/r1/Verified.json)

The editor remained clean. All 742 packages matched the ZIP and saved map, with 41 protected sources and 219 existing Git paths outside the campaign documents. All 783 registry entries matched after ignoring ephemeral class addresses. The 994 stair gauges, doorway probes, shoreline, banks, vehicles and other controls matched on the current level. The paired baseline uses the previous verified walk and benchmark on the same saved content and editor session.

## 16.2 · World Partition

Verified · World Partition is enabled. None of the 568 runtime actors or 78 editor-only actors used proximity loading.

[Actor inventory](../../../../../Saved/island-graybox/Review/16.2/r1/Actors.csv) · [Instancing](../../../../../Saved/island-graybox/Review/16.2/r1/Instances.csv) · [Predicted crossings](../../../../../Saved/island-graybox/Review/16.2/r1/Thresholds.csv)

MainPartition uses a 128 m base cell and a 256 m loading radius. No actor-to-actor package dependencies surfaced in the survey. The shared ground, collision, tall landmarks and large background groups stay loaded. The pilot targets one of the small local groups. Estimated threshold crossings only identify test locations. Live presence checks are needed to verify them.

The level has 556 dynamic meshes with 1,108,576 triangles. Its 3,450 firs and 6,511 ferns already share 126 instanced components. Their summed LOD 0 count is 18.52 million triangles before view culling. That total is not the number drawn per frame.

## 16.3 · Static geometry

Original retained · The static mesh trial showed no proven saving. The working map keeps the dynamic fragments.

[Original crash and disk check](../../../../../Saved/island-graybox/Review/16.3/r1/Trial/DiskCheck.json) · [Isolated comparison](../../../../../Saved/island-graybox/Review/16.3/r2/Measured.json)

Unreal asserted in StaticMesh.cpp at line 9811 during the transient test because the fragment mesh had no UV channel. No changes had been saved. Verified all 742 package hashes and 41 protected sources. An isolated mirror with a second copy of the geometry validated 6,336 UV corners before building. All 2,112 triangles matched the source and maximum position deviation was under 0.00004 cm. The static render mesh had 4,244 vertices. Its source had 1,408 vertices. These counts measure different representations and cannot establish a speedup. The rear view matched visually. An actor count guard interrupted further candidate images. The isolated editor exited cleanly. The real map reopened with no Map Check errors or warnings. Future bakes should preflight UVs away from the working map.

## 16.4 · Regional streaming

Verified · Enabled proximity loading on one nonblocking group of 85 ferns and 2,800 mesh triangles by the plane.

[Load and unload events](../../../../../Saved/island-graybox/Review/16.4/r1/Transitions.csv) · [Decision](../../../../../Saved/island-graybox/Review/16.4/r1/Gate.md) · [Saved controls](../../../../../Saved/island-graybox/Review/16.4/r1/Post/Final.json)

The player walked 1,984 m through 377 targets with 18 captures. The group was absent at spawn, appeared by waypoint 65, unloaded for 52.89 seconds on the lighthouse route and returned at waypoint 666. The largest frame intervals within 120 frames either side of each observation were 26.44, 28.41 and 19.81 ms. All four parts of the wreck remained present. The 46,290 moving frames had a 9.51 ms p95 and no interval above 50 ms. The full record includes 19 longer intervals outside that sample.

One external actor was saved. A duplicate report filename interrupted logging after the save. The read-only retry passed controls, with zero Map Check errors or warnings and a clean editor. The new viewport is 1939 × 863, previously 1385 × 654. These measurements establish streaming behavior at the pilot site. They cannot establish a map-wide performance improvement.

## 16.5 · Foliage

Verified · Limited distant rendering on one group of 495 ferns. Tree silhouettes, group placement and all collision are unchanged.

[Distance test](../../../../../Saved/island-graybox/Review/16.5/r1/Boundary.png) · [Views](../../../../../Saved/island-graybox/Review/16.5/r1/Sightlines.png) · [Measurements](../../../../../Saved/island-graybox/Review/16.5/r1/Pixels.csv)

At view scale 0.8 the 400 m setting produced a cutoff near 320 m. In 25 original, candidate and restored views the isolated group still occupied 3,825 pixels at 318 m and dropped from 3,798 to zero at 322 m. The cutoff is abrupt. At normal trail distance all 9,895 visible pixels of the isolated group at Out115 remained. At In460, 381 fern pivots within the view fell beyond the limit. This represents up to 96,012 triangles before occlusion and other culling. Full-scene differences were tiny at the measured route stops. No FPS gain was established. Only the Transition actor changed in this pass.

## 16.6 · Rendering and stalls

Measured · Minimizing the live editor more than doubled the uncooked game FPS at the same spawn. Kept existing shadows and project settings.

[Traversal and stalls](../../../../../Saved/island-graybox/Review/16.6/r1/Traversal.md) · [Review](../../../../../Saved/island-graybox/Review/16.6/r1/Review.md)

Two 8,800-frame uncooked runs used the same 2560 × 1440 camera, resolution settings and 640 median draw calls on quality 2. With the live editor visible, repeated quality 2 windows averaged 89.90 and 90.31 FPS at 87% scale, then 77.44 and 77.91 at native. With the editor minimized, rates were 189.06 and 188.09, then 159.63 and 160.27 respectively. The viewport and the game compete for resources. Compare only like conditions. These stationary numbers do not predict gameplay FPS.

Shadow quality 1 reached 191.46 and 164.52 FPS with the editor minimized. This small difference does not justify changing the project preset. No frame in either 4,790-frame steady sample exceeded 50 ms. The screenshots and a quality switch caused longer stalls outside those windows. A measured collection at frame 4,868 in the first run occupied 16.11 ms of a 28.32 ms frame. Recurring PIE spikes remain possible collection events, not confirmed causes.

Peak total device memory was 9,266 MiB at startup with the editor visible and 8,366 MiB minimized. Between frames 900 and 8,660 the peaks were 8,606 and 7,843 MiB. Minimum available RAM was 9.30 GiB. Hardware ray tracing stayed on. The previous uncooked HLOD builder import and experimental Python startup errors recurred. Check the isolated Development build separately.

## 16.7 · Readability

Verified · Reworked five worn propeller tips, the low cover at the coast approach and the upper stair landing light.

[Mirror inspection](../../../../../Saved/island-graybox/Review/16.7/r2/ColdRun/Events.jsonl) · [Propeller view](../../../../../Saved/island-graybox/Review/16.7/r2/ColdRun/Raw/After/ToPropsColour.png) · [Stair view](../../../../../Saved/island-graybox/Review/16.7/r2/ColdRun/Raw/After/L8DownTurn.png)

Kept the existing chipped finish and used 60 faces to form five worn gold sleeves. Three near tips read more clearly. The far tips still sit mostly in shadow. Replaced six faceted green mounds with 27 low rosettes. Raised an existing non-shadowing landing light from 5.2 to 8 cd. The lighthouse remains hidden at 346, barely visible at the top left at 360 and visible on turning at 370. It becomes clear at 411. No asphalt changes.

The editor encountered a native Python access violation before the save pass made an edit. All 742 map packages and 41 protected files matched the preceding pass. Recovery ran in a separate copy. Two initial attempts stopped before editing on the path and loaded actor checks. All 646 descriptors matched. The only unloaded group was the streaming pilot. Map Check was clean. Checked all 807 mirror inputs and transferred just the three verified actor packages while the real editor was closed. Kept the original copies.

## 16.8 · West shore

Verified · Added a 343 m trail from the wreck to the western shore. The normal pawn walked to the dry turnaround and back to the wreck.

[West shore report](../../../../../Saved/island-graybox/Review/16.8/r1/Review.md) · [Player views](../../../../../Saved/island-graybox/Review/16.8/r1/Gallery.html) · [Route measurements](../../../../../Saved/island-graybox/Review/16.8/r1/WalkMetrics.json)

The straight route intersects trees and granite. The northern shelf reaches 25.6°. We used the southern shoulder at E480 S1531 with a maximum sampled ground slope of 19.2° and two metres of clear space on either side. The branch runs about 343 m from the wreck to a turn at E422 S1500.75, about 1.83 m above the water. P03 remains a possible offshore location. Nothing was built there.

Added five map-owned actor packages with 49,468 dynamic mesh triangles, 41 firs and 383 ferns. All 3,435 sampled floor checks matched before and after, and all 154 tested large outcrop caps had collision. The walk covered 1,845 m from normal spawn via the shore and back to the plane. All 209 targets and 33 photos completed. Across 46,565 frames there were no footing or camera faults. Of 38,079 moving frames, p95 was 9.15 ms and the maximum was 49.00 ms. The complete trace had 34 intervals above 50 ms, all outside that moving sample.

The first PIE walk showed the tread disappearing in grass. A full soil overlay created a blunt pale end. The final version uses soil through the centre and peat on 1,205 taper and verge faces. Only the trail actor changed. The measured walk preceded this material change. Matched camera comparisons verified the new appearance. Static captures have different exposure from PIE. The angular verge, green proxy mounds at Hollow and sparse far beach remain visible.

## 16.9 · Packaged test

Partial · The Windows Development build ran on the installed UnrealGame runtime. Native project packaging and a clean exit remain unverified.

[Build review](../../../../../Saved/island-graybox/Review/16.9/r1/Review.md)

The original plugin list requires a temporary target for GameplayStateTree. Windows Application Control blocked the generated build rules. In a second isolated copy we used stock Unreal Engine 5.8 plugins, changed the copy’s default map to Lvl_GrayBox and disabled startup pip installation. The 747 island packages, camera dependencies and other staged content match the originals. BuildCookRun cooked 620 packages with zero errors and warnings in 238 seconds. The Development archive was 777,545,802 bytes. The first run used the packaged UnrealGame executable, verified byte-for-byte against the installed engine. A second attempt using the generated SurvivorDemo launcher was blocked by Application Control before launch. System protections and project settings stayed intact.

The stationary run produced six 2560 × 1440 images and 8,800 frames. The spawned BP_GrayboxShoulder used 70° FOV, a 185 cm arm and 600 cm/s speed. At quality 2 the two 87% windows averaged 193.50 and 196.92 FPS. At native resolution they reached 168.39 and 168.47 FPS. All 4,790 steady frames across six windows stayed below 50 ms. Cold launch logged at least 250 graphics and compute pipeline creation hitches. Thirteen intervals exceeded 50 ms outside the samples, seven early and six immediately after screenshots. Peak total GPU memory reached 8,166 MiB and available RAM stayed above 10.28 GiB.

Unreal logged a normal profiler exit request and closed the log, but the process returned 777003. The installed engine identifies this as a crash in the crash-reporting thread. The root cause is unresolved. Treat these measurements as a limited content test. Normal launcher startup, the project’s exact plugin configuration, reliable shutdown and packaged route performance still need verification.

## 16.10 · Recheck and preserve

Verified in PIE · Three walks reached all 1,087 targets. Review the west fork and upper stair camera before Phase 17.

[Final review](../../../../../Saved/island-graybox/Review/16.10/r1/Review.md) · [Interactive routes and performance](index.html) · [Package changes](Changes.csv)

Each PIE run began at the standard spawn with the usual 600 cm/s speed cap, 185 cm camera arm and 70° field of view. The 3,225.63 m lighthouse walk reached all 784 targets and recorded 142 photos across 119,810 frames. It passed 994 clearance checks with a measured minimum of 2.60 m. All 52 camera pull-ins recovered. The longest lasted 3.65 seconds and the largest displacement was 88.4 cm. Nearest measured clearances were 2.55 m by the wagon and 2.13 m by the service pickup. The 4,641 streaming samples counted the aircraft’s four mesh groups. The pilot fern group appeared at target 65, unloaded at 199 and reappeared at 666. The longest interval within 120 frames of these transitions was 20.49 ms.

Moving frame times on the full walk reached 9.42 ms at p95 and peaked at 32.21 ms. At waypoint 542 the maximum was 10.43 ms. The separate 94-target benchmark covered 1,331.30 m in 30,267 frames, with 15 photos. Its moving p95 was 9.15 ms and the maximum was 29.12 ms. The editor viewport was 1939 × 863. Direct speed comparisons to the smaller Phase 15 viewport would be misleading.

The final soil and peat trail passed all 209 targets and 33 photos. From spawn to P02 and back to the wreck, the pawn travelled 1,845.13 m over 46,230 grounded frames. No spring-arm correction or sightline block occurred on this run. The highest slope sampled on a 1 m grid was 19.23°. Moving p95 was 9.50 ms and the maximum was 30.10 ms. The complete runs had 142, 15 and 33 intervals over 50 ms respectively. None were in the moving samples. Across the three runs we observed at least 12.86 GiB of free RAM, at most 6,428 MiB of total GPU memory in use and a peak GPU temperature of 54.23 °C. No GPU thermal slowdown flags appeared.

For team review, check the two green forms at Hollow, the hard trail edge at the fork and the first tread on the eighth landing. The camera moved 54.9 cm in one frame on leaving the landing during descent. Phase 15 measured 55.3 cm there. This remains visible in the motion trace despite unobstructed rays. Camera behavior is unchanged. The comparison photos cannot establish whether gravel shimmers in motion. [Camera movement](../../../../../Saved/island-graybox/Review/16.10/r1/ArmComparison.csv) · [All 258 views](../../../../../Saved/island-graybox/Review/16.10/r1/Compare.html)

Three saved-map reloads and three Map Checks finished without errors or warnings. All 747 packages match the checkpoint. Five were added and five changed since Phase 15, with 737 unchanged. The 41 protected sources, camera dependencies, project settings and prior checkpoint remained intact. The separate Windows packaging limitations in 16.9 remain open. Work stops before Phase 17. [Checkpoint](../../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase16-2026-12-19.zip) · [Restore notes](../../../../../Saved/island-graybox/Review/16.10/r1/Restore.md)
