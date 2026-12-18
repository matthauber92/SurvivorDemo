# 09.0B r1 · Blackpine Parish and western housing

**Reserve a thematic link at P07 (E818 S1060 +23 m).** Keep the seven housing bars, P06 as a distinct possible hub, P08 as a police study and P09 as a church study. The Parish could supply a place name or destination on a sign. If a later story decision requires the existing Parish itself, assess a separate transition with an explicit return near P07. No transition or physical placement is approved.

[Site IDs](../../09.0A/r1/SiteInventory.csv) · North-up plan · Housing view · West approach

## What the other map contains

[Saved actor records](ParishActors.csv) and [types](Types.csv) identify 277 descriptors in `/Game/Survivor/Maps/Lvl_BlackpineParish`. These include 220 StaticMeshActors, one PlayerStart labelled Parish arrival, navigation bounds and Recast, 25 BP_ItemPickup actors, eight infected characters and five text actors. This level has a relief and supply setup of its own. Its pickups and infected are relevant to a possible transition review. No gameplay was executed.

| Parish evidence in its own local metres | Planning implication |
| --- | --- |
| 208 × 139 grounds and 156 × 86 nominal navigation bounds | Ground and navigation boxes overstate useful walking space. |
| Four old precinct walls form a 148.40 × 76.55 outer box. Fifteen road segments form a 135 × 11.90 strip along local X. | Wall bounds meet at the corners. The road ends within the perimeter. No open travel seam is demonstrated. |
| Arrival at (−7.75, 0, +1.08) beside the relief post. Church bounds centre near (97, 1.50) in plan. | Their 104.76 m separation is much shorter than the 229.44 m from P06 to P09. A rigid placement cannot match both pairs. |
| Saint Brigid church, ten headstones, the verger house, North cottage, West farmhouse and Grange cottage. Church box about 19.99 × 14.66 × 17.44. | Strong church and residential cues. The actor labels provide no affirmative evidence of a police station, records service, campaign hub, safe interior or medical chamber. |
| Relief post, eight vehicles, six concrete barricades and independent navigation | A supply area is plausible. Vehicle and barricade positions cannot establish usable lanes. No connection to the island was found in the [direct registry check](../../09.0A/r1/Editor.json). |

[Envelopes](Envelopes.csv) use runtime descriptor boxes. The 135 × 54.16 core proxy includes road, churchyard, homes, vehicles, roadblocks and relief actors. **98 static-mesh records have zero horizontal span on at least one axis**, including nine relief props and all six barricades. [Flat bounds](FlatBounds.csv) lists them. Blank or collapsed bounds do not imply empty space, missing assets or failed collision. The 14.55 × 9.42 relief proxy is especially provisional.

## Fit within the western group

- [Parcel tests](Parcels.csv) compare centred rectangles against horizontal projections of all 14 housing meshes, including roofs. The nearest projected housing at P07 lies 45.63 m away. Every orientation of the grounds includes a 69.50 m radius disk. A full centred transfer therefore overlaps housing. The same disk test fails to clear P06, P08, P09 and P19.
- Even the precinct and core rectangles overlap housing when centred on P07. [Yaw checks](Yaw.csv) cover half-degree steps over 180° of symmetry. At each step, a point on a projected housing triangle edge lies inside the test rectangle. Subtracting the maximum motion of that point to either adjacent quarter-degree limit leaves at least 7.087 m and 0.387 m respectively, rounded. This rules out keeping those whole rectangular areas clear at P07. It does not imply every individual object intersects or rule out all translated layouts.
- The separate churchyard proxy at P09 and relief proxy at P06 clear the bars at 0° and 90°. Those small tests support the role reservations only. Preserve the approach lanes and sightlines before considering any future footprint. No building or playable door has been evaluated.

## Recheck of the internal approach

| Leg | Plan length | Minimum separation from projected housing |
| --- | ---: | ---: |
| P06 hub to P19 supplies | 41.785 m | 25.910 m |
| P19 to P08 police study | 194.165 m | 28.953 m |
| P08 to P07 Parish study | 150.147 m | 10.648 m |
| **Through P19 and P08** | **386.097 m** | **10.648 m** |

[Segments](Segments.csv) use continuous segment-to-projected-triangle distances. Each leg has a clear synthetic 1.55 m eye ray. [Strips](Strips.csv) check the ground every ≤0.25 m on the centreline and ±2 m parallel lines. All 4,647 samples on these three legs have ground (+22.959 to +23.015 m), no overlying blocking surfaces above 5 cm, no road material and a maximum sampled face angle of 0.493° rounded up. These are unmarked open-ground lines. Keep through space beside future P19 and P08 uses, with a cue at each turn. No inference of capsule, camera, navmesh, corner swing or carried-body clearance.

The **171.213 m direct P06–P07 line fails**. The eye ray hits the southwest wall after 42.84 m and the line crosses B011 and B012. Avoid treating it as a shortcut. An optional P06–P08–P07 line measures 380.507 m with 9.959 m minimum projection clearance, useful for returning without visiting the supplies point. The [earlier study](../../09.0A/r1/Approaches.csv) also flags the northern approach from W1119.

## Provenance and preservation

Parish reader reads the hash-checked package's embedded ActorsMetaData and LevelBounds tags. It follows the installed UE 5.8 World.cpp tag writer, WorldPartitionActorDesc.cpp transform serialization and WorldPartitionActorDesc.h relative bounds order. Local relative transforms are interpreted in level coordinates, without resolving any parent attachments. The grounds box agrees with the saved level XY extents. Local X and Y are not island E and S. Fit and yaw use the prior verified mesh survey, independent of image scale.

[Final disk check](Check.json) on island-campaign-design at 87d1a3355 shows zero Git records, all 442 hashes unchanged and the Parish package matching 09.0A. The same editor PID 19460 was responding. This step needed no live query, editor interaction, map change, PIE, asset import, save or new capture. The last live map and dirty count are the timestamped 09.0A reading.


_Archive copy. Links to working scripts and earlier project files have been reduced to their labels. The original report remains under Saved/island-graybox/Review._
