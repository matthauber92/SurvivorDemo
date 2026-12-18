# Phase 11 · Terrain and shorelines

[Project tracker](index.html) · [Phase 10 reference](../2026-12-17-Phase-10J/Review.html)

## 17 December 2026 · Starting point

User approved 11.A through 11.E, then a team review. The three read-only reviewers cover geography, geometry and traversal. The original plan designated Unreal Codex as editor operator. From 11.A onward, the coordinator handled editor input. Unreal Codex prepared the scripts and monitored the results. No Phase 11.F work, visual polish, gameplay, camera settings or architecture changes in this stage.

Level `/Game/IslandGraybox/Maps/Lvl_GrayBox` on branch `island-campaign-design` at `87d1a3355`. The original Git state contained 34 untracked content packages and 313 campaign files. The [Phase 10 checkpoint](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase10-2026-12-17.zip) includes all 476 listed packages. Its SHA-256 is `41ee2b834d698257388866dca35becf68f3a345fbb03744c16e264e0f12854fd`. Each archived package was read back and matched against the approved manifest. The checkpoint does not contain unrelated project dependencies.

The V3 geographic references guide landforms. The scaled asylum and its 48 m drive take precedence over the older asylum heights. Keep the prior village reveal, open bridge axis, P02 probe clearance, exposed road edges and station approach in view during each review.

## 2026-12-17 22:16 -05:00 · 11.A · Performance baseline

The 1,731 m no-capture walk passed 128/128 targets. Five moving frames lasted 102–118 ms. The recurring delay needs profiling.

[Timing and cadence](../../../../Saved/island-graybox/Review/11.A/r1/Cadence.html). The pawn stayed grounded and the boom remained at 4 m. Moving p99 was 8.406 ms compared with 8.395 ms over the matching Phase 10.I route. The roughly 61.1-second cadence matches the configured cleanup interval. No direct trace establishes the cause. Editor selection and all 476 hashes were preserved. Unreal Codex prepared the tests. The coordinator launched them in the existing editor when its desktop helper failed.

[Pass record](../../../../Saved/island-graybox/Review/11.A/r1/Review.md)

## 2026-12-17 22:29 -05:00 · 11.B · Terrain audit

The terrain audit verified all 23 elevation controls and screened 29 candidate areas. One ridge conflicts with 13 station sightlines. Use the alternative farther east.

[Terrain survey](Terrain.html) · [Candidate atlas](../../../../Saved/island-graybox/Review/11.B/r1/Atlas.html) · [Waterline profiles](Shoreline.csv). Of 89,367 terrain triangles, the total projected land area is 4.019 km² within the 6 km² world. The independent contact test found no height differences in 9,836 samples across 193 shore segments. The rocky perimeter rises much faster than the beach and inland banks. Nine recorded walks and 1,428 sightline probes informed the plan. Exclude C4. Defer D3, E2 and E7. All five timing gaps from A were checked against the ground and stayed within 0.053 mm of their endpoint chords.

[Pass record](../../../../Saved/island-graybox/Review/11.B/r1/Review.md)

## 2026-12-17 23:03 -05:00 · 11.C · Mountain silhouettes

Six groups shape the mountain skyline and station ravine. The 5.08 km PIE walk reached all 592 targets and all 48 collision probes passed.

The central skyline and two ravine slopes keep the 355 m summit and all 1,428 protected lines of sight. All six meshes were closed, with no winding or degenerate-face errors. In preview, some facets were near black. We changed 234 faces to an existing slate material and verified 16 pixels before saving. Only six new external actors were saved. All 476 previous hashes matched after reopening. The 38 matched views and 46 PIE frames cover the approach, military spur and station return. The parked upward look shortened the camera to 3.443 m, then recovered to 4 m on movement. The pawn partially hides the dish and the near ground conceals the off-road drop. Moving p99 was 8.407 ms and the longest moving frame was 37.29 ms.

[Pass record](../../../../Saved/island-graybox/Review/11.C/r1/Review.md)

## 2026-12-17 23:45 -05:00 · 11.D · Coastal transitions

Eight new groups shape the coast and cove. The pawn walked 9.10 km through all 327 targets, including both sandy shoulders, both cargo berths and the wreck bypass.

All 64 probes, 1,505 sightlines and 2,099 joins passed. The team kept the taller connected rock profiles. Compared to trial heights, D7 and D10 centers rise an extra 0.62 and 1.46 m. The largest difference within a trial area was 10.02 m at the edge of D10. The steepest new off-route face reaches 89.23°. Original lower cliffs remain plain. A diagnostic camera 64 m beyond the map saw submerged sides. The dark patches on EastSand were solid shale. The uphill camera passed with under 1 mm spare clearance. All 482 earlier packages matched after reopening. Moving p99 was 8.401 ms with a peak of 38.706 ms. The editor returned clean.

[Pass record](../../../../Saved/island-graybox/Review/11.D/r1/Review.md)

## 2026-12-18 00:16 -05:00 · Scope and restart

The team extended the work through 11.J. The pause for monitor cleaning interrupted the first 11.E test after 313 of 317 targets. PIE shut down cleanly. The six new actors had already been saved and reopened. All 496 package hashes matched before resuming. The interrupted walk remains separate from the return over the dam and the quiet timing comparison.

Each subsequent change will have its own construction record. The final PIE runs will check the affected routes with all additions present. The team review follows 11.J.

## 2026-12-18 00:34 -05:00 · 11.E · Lake and dam

Six groups shape the reservoir, western dam foot and lake banks. Two starts covered all 317 planned points. The 128-target quiet repeat also passed.

All 48 surface probes, 790 joins and 1,505 protected sightlines passed. All 58 lake and reservoir edges matched. No existing packages changed. Map Check returned zero errors and warnings. The east shoulder exceeds the trial height by 0.50 m at the high edge. Upper slopes reach 83° off route. The stopped walk had 94 moving steps over 300 ms with continuous support across 6,047 samples. The camera briefly shortened to 2.295 m during a parked +22.725° look and recovered in 0.009 s. A second run completed 195 targets across the dam and annex, including the four pending points. Its annex look reached only +4°. The worst moving frame during the 128-target quiet repeat was 35.17 ms compared with 118.30 ms in 11.A. Repeat timing alone cannot establish a cause or a fix.

[Pass record](../../../../Saved/island-graybox/Review/11.E/r1/Review.md)

## 2026-12-18 00:48 -05:00 · 11.F · Road integration

Twelve tapered roadside formations now follow station and western bends. All 496 earlier packages are unchanged. Live checks follow in 11.J.

Checked 1,814 joins, 1,505 protected rays and 2,874 views along the road. The largest rise is 1.54 m. Of 150 steep road sections, 115 have a visible stone cue by the static test. The 35 remaining sections need review in 11.I. Dark pixels at the wreck fork traced to solid surfaces with the intended materials. Check again from the pawn. Map Check returned zero errors and warnings.

[Pass record](../../../../Saved/island-graybox/Review/11.F/r1/Review.md)

## 2026-12-18 00:57 -05:00 · 11.G · Forest floor

Thirteen groups add roughly two hectares of low terrain at woodland margins. Static checks found continuous support across 13 potential crossings.

The new surfaces reach up to 1.31 m above the original ground. We checked 1,397 joins and all 1,505 protected views. There were 19,377 static samples along the center and both sides of the crossing lines. Existing cover stayed clear by at least 37 cm. Some patches look ring-shaped in aerial views. Blend the moss with surrounding ground during later material work. All 508 earlier packages matched. Map Check was clean.

[Pass record](../../../../Saved/island-graybox/Review/11.G/r1/Review.md)

## 2026-12-18 01:09 -05:00 · 11.H · Asylum grounds

Ten removable groups shape the asylum’s lower rock terraces and upper banks. The 48 m drive, garden center and all 102 campus elements remain unchanged.

The new groups clear all 1,505 protected bearings. None of 1,650 additional dome and tower checks lost a previously open view. The center remains sparse in distant views. Lower rocks reach 49.5° off route. The two obstructed synthetic step views are excluded. The remaining 62 pairs include seven earlier stair poses. Broad before and after captures each missed three virtual shadow pages. Check live rendering and garden flights in 11.J. Map Check returned zero errors and warnings. The 521 earlier packages all matched.

[Pass record](../../../../Saved/island-graybox/Review/11.H/r1/Review.md)

## 2026-12-18 01:24 -05:00 · 11.I · Natural boundaries

Twelve new ledges mark all 35 remaining roadside gaps. All 150 cross sections have visible cues. Along the road, sight of the precise marker improved from 222 to 291 of 300 views.

Reviewed 68 matched pairs and traced dark areas to geometry. Nine HighLip misses and 13 shorter leads have a nearby visible cue. The drop itself can stay hidden. Least extra route margin was 9.1 cm, nearest exposed separation 67.4 cm. All 531 earlier packages match. Verified 543 hashes on disk, 366 evidence files, 503 actors and a clean Map Check. Carry the 96 live probes and both directions of the station road into J.

[Pass record](../../../../Saved/island-graybox/Review/11.I/r1/Review.md)

## 2026-12-18 02:48 -05:00 · 11.J · Final verification

Phase 11 is complete. The saved level has 67 new terrain groups. Four normal-pawn walks covered 22.10 km and reached 1,798 of 1,798 targets. Start your review at the HighLip descent and the garden stair turns.

Verified the saved level with 503 actors and 543 package hashes. All 476 earlier packages match. Git shows exactly the 67 expected external actor additions under Content and no other change outside campaign records. No asset, building, camera, lighting, project setting or gameplay changes were needed in J. The plan and angled view match 11.I byte for byte. All 23 geographic controls and 183 driveway vertices reconcile. Map Check returned zero errors and warnings.

| Run | Targets | Distance | Points of interest |
| --- | ---: | ---: | --- |
| West | 331 | 6.10 km | Coastal return, wreck bypass, three woodland crossings, western bends |
| Campus | 674 | 8.43 km | Three more woodland crossings, bridge, dam, both annex approaches, drive and all 12 garden flights both ways |
| Station | 665 | 5.84 km | P11 spur, stairs and pads, ravine, HighLip and all 13 shorter sightlines in both directions |
| Quiet | 128 | 1.73 km | Matched repeat without captures |

All 376 new collision probes passed in J, bringing the terrain total to 536. Checked 490,717 route samples with no lost support, camera contact or central obstruction. The no-capture repeat had a 99th percentile moving interval of 8.39 ms and peak of 34.69 ms. Two intervals over 33.3 ms were still 61.10 seconds apart. The original long spikes did not recur. All 97 moving frames over 50 ms occurred within a quarter second of a capture. The longest reached 170 ms. A standalone performance assessment remains open.

The three read-only reviewers recommend accepting the graybox. The road reads clearly at HighLip but the drop remains subtle. On 8 of 11 selected approaches the precise edge marker stayed hidden. Nearby rock had a clear sightline in all 3,723 checks. The camera shortened to 1.16 m at a garden turn, 2.26 m during the entry turn and 2.98 m on the station pads. It recovered in each case. Try the closer teammate camera here before adopting it. P22 had a geometry check only. Free roaming outside tested lines remains unverified. Keep the visible woodland color boundaries and subtle wreck silhouette for the later art review.

[Illustrated review](../2026-12-18-Phase-11J/Review.html) · [Field map](../2026-12-18-Phase-11J/Field.html) · [Package hashes](../2026-12-18-Phase-11J/Added-packages.csv)

[All 332 player captures](../../../../Saved/island-graybox/Review/11.J/r1/Walks.html) · [Restart notes](../../../../Saved/island-graybox/Review/11.J/r1/Restart.md)

Paused after 11.J for team review. Phase 12 has no assignment.

[Pass record](../../../../Saved/island-graybox/Review/11.J/r1/Review.md)

