Archived field report. Full linked evidence lives in Saved/island-graybox/Review/10.B/r1 in the working project.

# 10.B r1 · Southwest walking trial before cover

**Pass on each tested line in both directions.** One continuous PIE session from the existing south pier start. No loss of support, blocked turn, camera failure or unscheduled stop. No physical blocker requiring terrain work was found.

Interactive circuit and 54 captures · Track · Timing · Full-precision checkpoint log · Audit

## What was actually walked

The original pawn spawned at E1683.114199 S1660.160, centre Z3.011446. The sole Player Start stayed at +3.190 m. No temporary spawn, relocation or speed change. The input recorder used movement input and look rotation on the possessed BP_ThirdPersonCharacter. The cap was 600 cm/s, capsule radius 35 cm and half-height 90 cm, spring arm 400 cm and probe 12 cm. All 327 mesh collision checks matched the baseline in PIE.

The lead-in followed selected 08.12 west-road coordinates to E805 S1510. The test followed the coordinator's smooth bends in place of the earlier grid zigzags. E525 S1480 is an extra collinear observation. No nominated bend was dropped. All 130 arrivals are ordered. The pilot and its entry used 0.24 m acceptance radii. The preceding approach used 1 m. The largest error on a pilot arrival was 0.239987 m. The maximum sampled pilot line offset was 0.174 m rounded up.

| Leg | Horizontal m | Game seconds | Wall seconds |
| --- | ---: | ---: | ---: |
| Shore approach, excluded from pilot | 1047.7517 | 177.1284 | 176.735 |
| North apron west to P01 | 130.4904 | 27.3894 | 27.390 |
| Coast down to P02 | 358.2902 | 75.0341 | 75.047 |
| Southern climb to P04 | 308.6355 | 60.3216 | 60.313 |
| Northern escape down to P02 | 239.1838 | 53.5664 | 53.562 |
| Northern escape up to P04 | 239.1195 | 53.5622 | 53.563 |
| Early inland east to P01 | 222.9247 | 39.5722 | 39.578 |
| Early inland west to P04 | 222.6624 | 39.5244 | 39.516 |
| Southern descent to P02 | 308.7445 | 60.3324 | 60.343 |
| Coast up to P01 | 358.1945 | 75.0191 | 75.016 |
| North apron east to road end | 130.4359 | 27.3830 | 27.391 |
| **Pilot only** | **2518.681410** | **511.704801** | **511.719** |
| **Spawn to final hit** | **3566.433096** | **688.833235** | **688.454** |

Legs use consecutive end-hit differences, including view and turn holds. The lead-in includes the starting observation. Straight segments used normal input with braking near bends. Timing is for this stop-and-look protocol. The final stationary hold and braking added 3.604 game seconds and 0.064 m beyond the last hit. No corrected line or retest was required.

## What needs protection

- **Edge.** The smallest measured horizontal distance to the saved local ocean boundary was 8.393 m at E424.866 S1500.109 on the southern return. Subtracting capsule radius leaves 8.043 m. This is a point-sampled geometric margin to ocean mesh edges, not a fall barrier or permission to approach the water. P02 is the turnaround. P03 remains offshore. No crossing, P21 hub leg or off-route P22 walk was attempted.
- **Support.** All 82,554 track rows were grounded on Peninsula ground. The 2.4 m traces agreed with the saved triangles within 0.000005 m. Sampled capsule-base gaps were 0.019–0.0701 m. The steepest face was 28.29° on the northern route near E484.94 S1427.72. The largest magnitude along-track grade over approximately one metre was 25.13% on the coast uphill. Geometry precheck uses shorter 0.25 m intervals and gives different local peaks.
- **Turns.** 52 measured transitions compare the planned change with the chord entering each hit from 0.9 s before and leaving toward 0.9 s after the hold. Examples include 77.57° near E415 S1510, 76.26° near E400 S1520 and 172.83° at the first P02 reversal. Keep the turn areas and camera backswing clear. The trial does not establish continuous full-speed cornering or width for carrying a body.
- **Camera.** Arm stayed at 4 m. No 9 cm camera overlap, pawn-centre obstruction or retraction. The lowest vertical camera clearance above ground was 0.428 m at the coast arrival. Low props there could obstruct the view. Preserve the reverse wreck silhouette, the sea window at E525, shore view, southern approach and east return. The graybox has a black sky, deep shadows and few route cues. Ground support alone says little about whether a new player will find either route.
- **Sampling.** Intervals records 56 timing or spacing outliers against 50 ms game, 150 ms wall or 0.30 m step thresholds. The largest game interval was 0.400 s while stationary at startup. Largest moving step was 0.217 m rounded up. No movement or camera exceptions. A final stationary shutdown tick counted by Progress is outside the CSV. Per-leg statistics, extrema and capture transforms and hashes keep the limitations visible.

## Return state

PIE shutdown at 00:08:40 EST on 17 December. Recorder off, same PID 19460 and Lvl_GrayBox, 410 matching actors, zero dirty packages. Disk comparison shows branch island-campaign-design at 87d1a3355, 442/442 hashes unchanged against the archive and manifest, no settings delta and the same 39 untracked tracker files. No project edits, saves, gameplay, cover or terrain changes.
