Archived field report. Full linked evidence lives in Saved/island-graybox/Review/10.C/r1 in the working project.

# 10.C r1 · Two removable southwest forest groups

**Guided is saved and visible.** The common forest edge and the guidance additions are separate nonblocking DynamicMeshActors. Open is the common group alone, shown by excluding the guidance actor from the capture component. No visibility setting on the map was changed to produce comparisons. The next walking test is pending.

Compare 18 views · Full frame register · Actor paths and transforms · New package removal list

## Read the pilot in player view

The V3 aerial and top-down reference show an irregular apron around the aircraft with trees above the cleared wing tips. I kept the west exit and road-facing side open, placed overlapping patches toward the tail and north edge, and reduced grouping toward the sea. Plan, common · Plan, guided · Oblique

| Comparison | What to check |
| --- | --- |
| North, open · guided | The second group breaks up the initial campus skyline but leaves a gap onto the clock. Four of five sampled bearings now meet foliage. NorthPIE repeats the eye, rotation and aspect recorded at 10.B frame 78 with a 90° lens and no pawn. |
| P01 inland, open · guided | The extra clusters narrow the view on both sides of the diagonal. The centre remains open with a lighthouse glimpse. A player can still take the inland line. |
| Wreck coast · reverse · unlit reverse | Keep the tail and low wing legible. The shadow side can merge with the black sky. The unlit supplement disables Lighting on transient scene captures only. |
| West flats · return east | Staggered conifers, shrub islands and rock groups give depth along both sides of the unmarked approach. The coast end is sparse. |
| E525 · E515 · off-line P22 | The band of water is retained. Lit PNGs match between variants here, at WreckBack, ShoreSea and P21Hub. Neither group adds a vessel. |
| Uphill, open · guided · wider bearing | A lone tall tree at E504 S1397 and a slanted boulder at E497.7 S1393 read together against the skyline. Both belong to guidance. They signal the higher ground from P02 without occupying either exposed exit. |

The camera definitions retain the 10.A transforms where available. The 72 validated images include lit and unlit pairs. Capture log verifies transforms, lens and 77 hidden guides. The original exports in Raw and RawNeutral contain surplus bytes after IEND. Matched and Neutral retain the complete PNG streams without the surplus. Only the capture component used the lighting override. The V3 references are visual direction, not scale data.

## Geometry and clearance

| Group | Conifers | Shrub masses | Rocks | Vertices | Triangles |
| --- | ---: | ---: | ---: | ---: | ---: |
| Common | 229 | 48 | 8 | 25,461 | 48,866 |
| Guidance | 66 | 26 | 1 | 7,588 | 14,540 |

Feature ledger uses zero-based row order, with feature 0 on the first data row. It records stem or mass centres, terrain elevation, radial envelope, vertical range and geometry offsets into mesh buffers. Palette gives seven sRGB swatches, roughness 1 and specular 0. Tapered stems carry four or five faceted crown tiers with varied heights and lean. Shrub and rock bases have buried, terrain-following skirts. Collision, overlaps and cast shadows are disabled. These proxies are visual only and can be walked through outside the intended routes.

- Offsets check conservative full-height projected disks. Minimum edge distances are 6.169 m to the proposed path lines and 7.122 m to aircraft part boxes. P04/P05 centres remain at least 60.90 m away and P21 at least 185.04 m. No cover was placed at housing, in the water, on a road or on the exposed steep turns.
- Actual checks the horizontal position of every 10.B pawn centre and camera against the enclosing disks. Minimum clearance is 6.125 m from the centre and 4.527 m from the eye. Sweeps additionally subtract each leg's largest recorded offset and step plus 1 mm from the nominal clearance. Subtracting the full 4 m arm and 0.12 m probe still leaves at least 1.821 m. These checks protect the recorded route. They cannot validate future free exploration or substitute for a live repeat.
- Sightline tests intersect the new triangles. A feature number of −1 means no hit in that group. The last column names existing geometry in the ray, which may include the target itself. No new mesh crosses the tested P01 wing, lamp, early centre or sea bearings. The terrain still screens P03 from inland.

## Saved state and removal

Start recorded UE 5.8 PID 19460 on Lvl_GrayBox with 410 baseline actors, one south start, no dirty packages and PIE off. After build and after final capture report 412 actors. The whole-set matches flag is false because of the two additions. The original_410_match flag is true. Both new meshes matched all specified vertices, triangle index sets, material slots and collision flags after save. Both callbacks ended with the viewport and selection restored, PIE off and no dirty packages. This is in-session verification. No map reload was performed.

Save allowlist and saved hashes include only the two new external actors, a new external folder and seven shared materials. 452-package comparison and Git check confirm all original 442 hashes, project settings, branch and HEAD unchanged. Git shows the ten additional untracked files and the 39 tracker files. No terrain, building, Fab, gameplay, light, sky or start changes.

In the Outliner under **10 - Southwest forest pilot**, hide **SW10 - Guidance and return pair** for an editor-only open preview. Both actors are visible in the saved state. For later authorized removal of guidance alone, target only the Guide actor in Undo.csv. Leave the common actor, folder and shared materials intact. For full removal use the order column, checking package identity, hashes and current referencers before removing any shared material. Do not remove any of the earlier 442 files. No undo was applied.
