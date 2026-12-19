Archived field report. Full linked evidence lives in Saved/island-graybox/Review/10.A/r1 in the working project.

# 10.A r1 · Southwest baseline

**Ready for the no-cover walking study.** The existing shore start, terrain and buildings are unchanged. The western trail candidates remain unwalked. Fixed views · Camera register · Protected legs · Package comparison

## Starting state

- Before and after agree on island-campaign-design at 87d1a335520adf97ac14ba024a558377cde24d58. Git has 39 untracked Docs/Campaign files only. No project, config or saved island package changes during the checks. All three island trees match c5de9726e. The coordinator owns the tracker.
- The Phase 08 checkpoint matches its SHA-256. All 453 ZIP members passed CRC checks. All 442 archived packages match the internal checksums, approved manifest and current saved files byte for byte. This verifies the archive without restoring or extracting it.
- UE 5.8 PID 19460 on /Game/IslandGraybox/Maps/Lvl_GrayBox. Live before and live after show zero dirty packages, PIE off, 410 matching actor paths, labels, locations and scales. The only Player Start is South pier - inland start at E1683.114199 S1660.160 Z3.190, yaw −14°. The 08.12 player settled at centre Z3.011446. Keep the original start and normal movement for field checks.
- No saves, conversion, terrain work, gameplay, cover, asset changes or persistent captures. No new editor instance. Reuse the 08.12 geometry and collision evidence, including the six campus role shifts, 60% buildings and 48 m drive. The earlier circuits prove the recorded lines only.

## Repeatable views

15 new transforms give fixed 960 × 540 perspective views at 90° horizontal field of view, 1.54 m above ground. Eight retained views include the plan, aerial, bridge and dam. Camera coordinates are in world cm, angles in pitch, yaw, roll degrees. E = 1500 + Y/100 and S = 1000 − X/100. The register distinguishes eye height from ground, supplies exact lens settings and hashes the PNGs. Use the same transforms, resolution and hidden survey guides for later comparisons.

- Wreck road end is in deep shadow. The reverse angle reads the split fuselage and low wing better. Preserve both the northern apron and the earlier player approach.
- P22 frames the sea between slopes. It is a sightline, not a required trail vertex. P02 is dry land and P03 is only an offshore reservation. The 41.23 m plan gap is not walkable evidence. Keep a way back from shore.
- The road band reads at P21. Retain the hub bearing, return view, and open alternative from P01. The closed admissions front crops the top of the mass. Use the wider reference for the full approach.
- The black sky, low shadow contrast and static capture rendering limit what can be inferred about cues. These are transient fixed cameras, not PIE arm tests. Events records all 15 captures with 77 guides hidden. The last assertion after callback removal compared viewport strings containing changing memory addresses. Independent validation removes only the pointer tokens and timestamp, then verifies exact state equality. The raw log retains the assertion. As in 08.12, raw exports have surplus bytes after PNG IEND. Matched/ contains the validated image streams through IEND with no pixel conversion. All 23 PNGs passed chunk CRC, size and decompression checks.

## Protect both route choices

Phase 09 trail studies are the source of truth. 233 ordered points agree with saved ground within 0.0005 m. 9,948 samples at intervals ≤0.25 m check all ten lines. Grades measure rise over horizontal distance along the line. Triangle angles measure the whole face in degrees and can be steeper across the line.

| Pilot leg | Plan m | Maximum sampled grade | Watch for |
| --- | ---: | ---: | --- |
| apron | 131.00 | 0.73% | Go around the north edge. A direct cut crosses the airframe. |
| coast | 417.63 | 15.66% | Descent and visibility at the break of slope. |
| climb | 373.35 | 17.17% | Southern dogleg near water. The earlier sample was 15.8%. |
| escape | 256.07 | 21.49% | Northern exit and cross-slope drift. The earlier sample was 18.2%. |
| early | 222.99 | 3.94% | Easy inland bypass can reveal treatment before the shore. |
| hub | 260.48 | 16.61% | Keep the P21, C33 and P06 turns readable both ways. |

No above-ground mesh appeared on the six sampled centrelines. This does not certify swept pawn width, turn radii, camera recovery or a return carrying another character. Preserve town via P19 and P08, church and the later military approach. Direct P06–P07 remains a **blocked control** at B011/B012. Retain the 08.12 roads, pier, bridge and dam joins, blind portals, maze bypass, formal garden turns and station stairs. Preserve all structures, the shore start and the offshore gap. No new corridor width or construction permission is implied.
