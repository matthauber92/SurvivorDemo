# 09.0A r1 · Geography and campaign site inventory

**Recommend keeping the wreck, vessel shore contact, stabilization site and first permanent hub distinct.** A player cutting inland can see the treatment cue before reaching the coast. The narrative needs a way to recover missed information in either order. Keep the option of a directed introduction without assuming unrestricted access to every interior.

[Site inventory](SiteInventory.csv) · North-up plan · Aerial · Phase 08 verification

## How to read the 55 pins

E increases right, S down, measured in metres from the northwest of the 3,000 × 2,000 m frame. Z is metres above ocean datum. For the 720 × 480 plan use (0.24 E, 0.24 S) from the top left. C01–23 retain 08.12 role coordinates, including the six shifts. C24–33 add measured anchors. Their Z values refer to the named surface, sometimes beneath another solid. Each face index belongs to that mesh. A control point is not a spawn location.

P01–22 are proposals or study points. A reservation holds a possible use, an option identifies a decision or approach, P05 substitutes for P04, and three projections carry **surface Z only**. No underground floor heights, connections, assets or campaign gates have been established. Acts follow the reference proposal *Extraction Shooter – Revised Campaign and Endgame*, §§4–6, as a way to organize the inventory. Names and placements remain open to review.

## First deployment and later returns

| Decision | Evidence and implication |
| --- | --- |
| Start | Current normal shore spawn is near E1683.114 S1660.160 on ground +2.090. W203 reached the east side of the wreck. A direct cut to P01 intersects wings and fuselage. Keep a way around the debris for a possible crash opening. No forest or new spawn is assumed. |
| Separate SW vessel | At S1500 the [ground edge](Coast.csv) is near E411.458. E425 is 13.542 m inland along that line at +1.908. Keep P02 as the search point. Place P03 for study 41.23 m away at **E385 S1490 Z0**. All 81 samples around it hit ocean. The shore disk has only 69 ground samples with faces up to 40.64°. No berth, depth, boarding or safe crossing inferred. The existing eastern freighter and quay stay distinct. |
| Discovery | The test ray to a +6 m vessel cue hits fuselage from W203 and terrain from P01. It clears at P22 and P02. P22 is a sightline on a slope, unsuitable as a pad. Keep an inland clue at the wreck and a shore clue back up the slope. The beacon can draw attention away from both. |
| Stabilize | P02 to P04 measures 205.18 m in plan, reaching a 27.20° face. Via P22 it is 211.58 m and 25.61°. The +4 m treatment cue is hidden from both coastal points. The much easier P01 to P04 line is 222.99 m at up to 2.39°. Allow early discovery. E565 S1350 +23.494 varies 1.71 m across samples. P05 lies 48.92 m away on a flatter patch if needed. |
| Permanent hub | P04 to P06 is 213.82 m direct or 260.48 m via P21 and C33. A +5 m hub cue appears on the latter two rays but is screened at P04. P06 sits near the southwest fringe, 29.09 m from the nearest housing part box. Its sampled ground spans +23.00 to +23.12. Keep the bend and western escape open. |
| Blackpine and town | P06 to P07 crosses B011–012. The 386.1 m detour via P19 and P08 avoids sampled solids. From W1119 the north bar obstructs a straight approach too. P09 can be read from P08 while screened from the hub. Preserve gaps, existing homes and the beacon silhouette. No town interior or Parish travel has been verified. |
| Clearance | P10 sits 27.86 m west-southwest of C32 on the approach to the cargo grade. All 81 samples miss the road material. The +3 m cue clears from C32, P20 and the bridge. A checkpoint may gate information or permissions while open ground lets people approach from several sides. |
| Restricted sites | P11 has a gentle local disk but the 85.60 m tie to E804 reaches a 23.70° face. Test an oblique approach before assuming vehicle or recovery access. P12 has a 39.96 m tie to E761 and only 23.70 m clearance to the nearest annex box. Keep it small. P13 lies 56.95 m from W230. The P08 shortcut crosses B009–010. P06 to P13 is a separate 323.31 m study line without sampled overhead solids. |
| Underground | South and west recesses end at walls. P14 and P15 identify exterior approaches only. The existing overhead arches explain the mesh hits. Preserve the surface return at both. P16 is a north search projection for the original HQ, P17 lies beneath K118 in the ward mass and P18 is a separate quarantine projection. Drive rays are screened by the campus. Do not assume the portals connect to one another, a lift, or a mainland route. |

For an early retreat, preserve the housing perimeter and south fork toward the village. From industry, compare the bridge back to west housing with the lower lakeside road to the shore. From the dam, retain the annex loop or plant-side exit. Above, retain the maze bypass, nursery return, and station switchbacks. These are options, not claims of continuous new mission routes. Keep the drive at 48 m outside diameter, closed entries legible and garden turns clear for camera recovery. Carrying a body, rapid extraction and alternate gates need separate play checks.

## Measurement limits and state

- [Start](Start.json) and [end](End.json) match branch `island-campaign-design` at `87d1a3355`. Both checks match all 442 package hashes to the manifest, with zero committed island differences from `c5de9726e`. Ordinary final Git status also returned zero records.
- [Editor read](Editor.json) at 23:28:38 EST on 16 Dec 2026 found SurvivorDemo PID 19460 on Lvl_GrayBox, PIE off, zero dirty packages before and after, 410 actors matching paths, labels, locations and scales. Registry query identified two separate World packages, /Game/IslandGraybox/Maps/Lvl_GrayBox and /Game/Survivor/Maps/Lvl_BlackpineParish. Neither showed a direct hard or soft package link to the other. No other map was opened. Indirect or scripted travel remains unknown.
- Survey and measurement definitions use 08.11 triangles, part boxes, 08.12 readback and collision. All 327 saved meshes matched at readback. Package identity supports reuse. No fresh mesh export, PIE, map edit or new screenshot was needed.
- [Site probes](SiteProbes.csv) sample a 15 m radius at 3 m lattice intervals. Box distances are conservative horizontal distances to separate blocking parts, excluding terrain. Neither is a build clearance. [Approach lines](Approaches.csv) sample ground at ≤1 m intervals and flag blocking mesh surfaces more than 5 cm above it, including overhead objects. Angles are sampled triangle inclinations, not longitudinal grades. [Ties](Ties.csv) use walked milestone coordinates. The new chords themselves were not walked.
- [Sightlines](Sightlines.csv) intersect two-sided triangles on the 322 camera-blocking meshes. Eyes are 1.55 m above the anchor and aim points use explicit hypothetical heights in Measure.py. Clear rays say nothing about actual legibility, shadows, vegetation, streaming, or camera movement. The original graybox rendering and camera limits remain in the linked Phase 08 report.


_Archive copy. Links to working scripts and earlier project files have been reduced to their labels. The original report remains under Saved/island-graybox/Review._
