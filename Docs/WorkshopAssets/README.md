# Lazarus workshop inspection

Open [Review.html](Review.html) locally for matching surface, clay and numbered UV views of every exhibit. Use [Review.csv](Review.csv) for review status and notes. The [station index](StationIndex.jpg) follows the same order as the gallery. All images come from Unreal. The camera used for the comparison views has a darker background than [the player view](Views/player.jpg).

## Using the map

Open `/Game/Survivor/WorkshopAssets/Maps/Lvl_Wrokshop_Assets` in Unreal Engine 5.8. The spelling matches the requested map name. Select Play from Player Start. The map uses the existing BP_InteriorTestGameMode and BP_InteriorSurvivor. The player starts facing the center aisle. A is street furniture, B is glasshouse equipment, C is service equipment and ivy, and D is wild growth. Each row counts from left to right as you face the rear WORKSHOP sign. Move across the wide aisle in front of each row. Use the editor to get closer than the third-person camera allows.

- In the World Outliner, expand Workshop / 02 Stations and select the exhibit by code. Press F to focus. Press G to toggle editor icons. Use Wireframe for triangles and Lit for surface detail.
- In the Static Mesh Editor inspect UV channel 0, normals, tangents and complex collision. D06 shows the same pot with the normal material, neutral clay and a numbered grid.
- To diagnose another mesh in Unreal, make a temporary child of its MI in a scratch folder and assign the child on a disposable copy of the actor. Set Clay or UV_Check to 1, leaving the other at 0. Both at 0 gives the production-color preview. The checker is sized for the atlas aspect ratio. These controls are also available without changing anything via the offline page.
- Record the station, angle, material view, severity and suspected cause in the CSV. Keep the original source files unchanged until the fix is agreed.

## First review priorities

1. **A04, C05 and C06** have the highest shares of surface over 8∶1 UV stretch. Inspect the bin’s rolled hood and trim, and both ivy stem networks. The checker shows repeated labels and elongated cells on the bin trim. Intentional atlas reuse is common here. Review the final texture under grazing light before remapping.
2. **D05** has four very small triangles whose average vertex normals oppose the geometric normal. The original GLB triangle indices are 7372, 11820, 11980 and 11982, using zero-based indexing. Their heights above the source pivot are approximately 188.51, 190.67, 205.08 and 205.12 cm. Check for a dark fold or flicker on the upper branches. The shared-edge winding test passed. This is a shading flag, not a confirmed hole.
3. **B06** uses a separate emission map and Lamp_Gain. It does not include a dedicated light actor. **A06** needs inspection from both sides for the hanging connections. **A03** has fine chain geometry worth testing at distance.
4. Before shipping, define simple collision for movable props, choose per-asset LOD and culling targets and evaluate thin foliage at gameplay distance. Author a separate lightmap UV set if static baking is planned. Wind, gameplay interactions, cooking and target hardware profiling are outside this audit.

## Checks performed

- The original workshop contains 23 GLBs and 70 texture inputs. All 93 input hashes matched the workshop manifests. Byte-identical textures share Unreal packages. This yields 58 distinct asset textures plus two diagnostic grids. Unreal reads base color and emission as sRGB, masks as linear ORM and OpenGL normals as normal maps with green inverted on import.
- All 23 meshes are placed at unit scale. LOD0 has 157,575 triangles across the unique exhibits. Imported triangle counts match every GLB. Bounds agree within 0.01 mm. The seven vegetation assets use two-sided materials and no blocking collision on display. The 16 hard surfaces use complex-as-simple static collision. The plinths and floor block the player. No dedicated simple hulls, secondary UVs or lower-detail LODs have been authored.
- Geometry analysis used GLB triangles with positions welded to six decimal places in meters. No duplicate faces, nonmanifold edges, shared-edge winding conflicts, zero-area faces, collapsed UV triangles or out-of-range UV coordinates were detected. The seven plant meshes have open boundaries where leaf or blade sheets end. The 16 hard-surface meshes had no open edges. These checks do not exclude intersecting parts or small gaps between separate shells.
- The stretch columns measure the percentage of 3D surface area where the ratio of principal tangent scales exceeds the indicated threshold, with UVs converted to pixels. They are triage measures, not a pass/fail judgment. A unique non-overlapping unwrap was not required for these shared atlases.
- UE 5.8.4 reopened the saved map with zero map-check errors or warnings. The map has 23 primary exhibits, three diagnostic pot copies and one Player Start. Binding, map type, bounds, scale, collision and material checks were repeated after reload. The normal pawn traversed all four cross aisles, the length of the center aisle and the return to the entrance in PIE, covering about 210 m across 17 waypoints. The capsule stayed at a constant height on the level floor. Individual exhibit collision against weapons or physics objects has not been tested.
- The GLBs and editable assets remain in the sibling SurvivorDemo-AssetWorkshop directory. They are needed for source edits or reimport. The map uses native Unreal packages. Diagnostic source grids are included in this folder. The automated workshop remains separate from the game project.

