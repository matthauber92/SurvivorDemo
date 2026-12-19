# Phase 14 · Wreck to lighthouse

18 December 2026 · island-environment · /Game/IslandGraybox/Maps/Lvl_GrayBox

[Campaign tracker](../index.html#nature) · [Pass log](Change-log.md) · [Approved V4](../Concepts/Lazarus-Crash-Site-v4-Rocky-Approach.png) · [Close concept](../Concepts/Lazarus-Crash-Site-v2-Twin-Prop.png)

![V4 rocky approach](../Concepts/Lazarus-Crash-Site-v4-Rocky-Approach.png)

The player should see the light across broken ground, lose part of the route among firs, then rediscover the tower from a higher ledge. Shape terrain and sightlines first. The concept guides composition. The measured level governs distances and the aircraft's broken wing.

## Camera controls and fixed anchors

[PIE wide](../Concepts/PIE-Wreck-Overlook.png) · [PIE front](../Concepts/PIE-Wreck-Front.png) · [North-up headland](../Concepts/PIE-Wreck-Headland.png)

Coordinates are metres east, south and above datum. The wreck remains at E765.6 S1509.8 Z24. The lighthouse stays at E300.8 S1107.4 with its ground near Z38. Their horizontal separation is 614.8 m. Check the actual land contours before shaping a path. Keep the existing coastline, roads, radio mast and other buildings.

| Frame | Unreal XYZ in cm | Pitch | Yaw | Horizontal FOV |
|---|---|---:|---:|---:|
| Overlook | −53029.315, −72395.821, 3310 | −11° | −27° | 76° |
| Front | −49805.854, −73982.846, 2556 | −0.8522° | 160.5202° | 70° |

Use 1376 × 646 or the same aspect ratio. Use the normal shoulder camera for play checks. The existing lantern centre is about 4.6° above a standing eye at the wreck. At 100 m toward the beacon the sightline is near Z33.6. Check actual occlusion with the pawn and canopy. Do not cut a broad straight avenue to keep the light visible.

## Order of work

1. **14.2 · Measure.** Keep interrupted r1 (70/94) separate. Complete a fresh r2 normal-speed 94-target shore walk with unchanged camera and route. Record moving-only performance, the 250 m subset, photographs, candidate metadata and budgets. Survey terrain and existing tower read-only. Keep the new path out of these timings.
2. **14.3 · Prove the clearing.** Start with reversible shapes in the 250 × 250 m square centred on the plane. Looking northwest, raise an irregular granite shoulder to the right and a sheltered notch to the left. Bury rock toes, taper joins and grade the exit into existing terrain. Record edge positions and grades. Keep both aircraft bypasses, P01, coast turn and eastern return open. Test fir and fern groups, rocks and dirt sparingly with isolated dependencies. Compare both frames, the reveal at the last grove and apron, controls, collision and frame costs after reopening. Walk the west notch both ways separately. Resolve failures before rollout.
3. **14.4–14.5 · Woodland.** Carry forward the original district canopy and understory passes. Stagger groups around the ravine and avoid covering the landmark, shoulder camera or readable path bends. Keep proxy replacement and dressing independently reversible.
4. **14.6 · Relief and exploration space.** Survey and connect the wider corridor in short sections. Build offset outcrops, a wooded low crossing and a rising shelf with glimpses of the next bend. Preserve a safe retreat and existing alternate routes. Complete the mountain and station bend work too. Compare the lighthouse envelopes below before final grading.
5. **14.7–14.8 · Headland and overgrowth.** Integrate the selected tower footprint into dry rock. Check contact, drop edges, coast transitions and station access. Retain the wider shoreline and abandoned-site passes. Keep the sea distant in the crash view.
6. **14.9–14.10 · Prove and pause.** Walk from wreck to lighthouse and back separately from the benchmark. Record actual travelled distance, slope transitions, beacon glimpses, any camera correction, pinch points and return cues. Repeat the fixed controls and original benchmark. Save only owned changes, reopen, verify dependencies, checked packages, map errors and rollback list. Archive the evidence and pause for team review.

## Lighthouse fit study

[Compare the floor plans, stair clearance and optional basement section](Lighthouse.html)

The existing exterior bounds indicate a 12.8 m skirt, 10.7 m maximum shaft width, 9.08 m crown platform and about 42 m overall mesh height. These measurements describe the shell. Confirm the taper and useful floor area at each landing.

Compare the current mass against a broader version at the same height, then a modestly taller option only if distance views justify it. Start around 14–16 m outside at the lower shaft and 10–12 m at the upper occupied floor. Keep the silhouette tapered and the lantern legible. Size the crown independently. Judge from the wreck, trail, entry and gallery. Keep the smallest option that provides useful exploration space and a distinct silhouette. Save the comparison and dimensioned plan and section before committing a shell change.

Allow for walls and a usable room beside the stair. Trial a 1.6–1.8 m clear stair, turning landings around 2 m, a 1.4 m clear doorway and at least 2.4 m clear headroom as starting targets. Verify the real pawn, shoulder camera and turns in a reversible mock-up. Try a perimeter or return stair with an open central work area. Avoid shrinking the player or widening the entire building uniformly.

Reserve an optional dry B1 service space below the plinth with a stair continuation and landing. Test a floor roughly 4 m below entry against actual rock depth, water, access, floor collision and camera clearance. A buried room could extend inland where the headland permits. Leave intact ground and a safe closed floor until a basement build is approved. Record feasibility or conflicts. No finished interiors, gameplay systems or unrelated building edits.

## Ownership and review

One implementation thread and one editor operator. Use owned variants and duplicate every used Fab dependency before editing or placing production copies. Audit hard and soft references and retain originals. Preserve existing user edits and settings. Keep the earlier checkpoint and per-pass package manifests. Limit each pass to a reviewable change with matched pictures. Stop at a failed pilot or safety issue for correction and at 14.10 for team review.
