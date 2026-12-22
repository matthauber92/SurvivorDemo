# Lazarus workshop · I / Waterfront

Open `/Game/Survivor/WorkshopAssets/Maps/Lvl_Wrokshop_Assets`. Follow the center line to row I beyond H. The ring is on the left and the dried seed heads on the right.

![Waterfront stations](Views/Hall.png)

| Station | Triangles near / middle / far | Collision | Inspection |
|---|---|---|---|
| I01 · West Quay rescue ring | 7,116 / 4,056 / 1,992 | BlockAll · board and twelve ring segments | [Lit](Views/QS38_UE.png) · [Detail](Views/QS38_Detail.png) · [Clay](Views/QS38_Clay.png) · [UV](Views/QS38_UV_Check.png) · [Middle](Views/QS38_LOD1.png) · [Far](Views/QS38_LOD2.png) |
| I02 · Winter umbels | 10,068 / 7,376 / 2,896 | NoCollision · the display base blocks movement | [Lit](Views/FG39_UE.png) · [Detail](Views/FG39_Detail.png) · [Clay](Views/FG39_Clay.png) · [UV](Views/FG39_UV_Check.png) · [Middle](Views/FG39_LOD1.png) · [Far](Views/FG39_LOD2.png) |

## Checks and corrections

1. **Geometry** — Reopened both Blender copies, reimported GLBs, compared bounds, full-detail triangle counts, normals, tangent lengths and UV triangle areas. Dry blades are intentionally two-sided. All three plant meshes retain the root pivot at grade.
2. **UVs and surfaces** — The atlas regions are reused. Color is sRGB, ORM is linear and Unreal flips green on NormalGL. Six packed maps match source pixels. Added per-vertex shading on the copies. Keep the Polish02 masters and the diagnostic grid with the new instances. Lightmap generation is configured but no lighting bake was tested.
3. **Distance models** — Unreal automatic simplification left seeds floating. Two purpose-built Blender variants thin the grass and remove entire spokes. Copying a mesh into a generated LOD caused a UE 5.8.4 mesh-editor access violation. The level was already saved. After restarting, removed the generated plant LODs and imported each GLB directly with import_lod. Use the direct file route for future revisions. Initial tangent warnings cleared on rebuild with imported normals and tangents. Check very thin twigs under target platform anti-aliasing before dense placement.
4. **Editor and traversal** — Reloaded the saved level. Map Check returned zero errors and warnings. All 19 trace results matched expectations. The BP_InteriorSurvivor_C pawn reached all 14 targets using movement input and returned to the entrance over 146.1 m. [Left station](Views/player4.png) · [Right station](Views/player7.png) · [Route](pie.json) · [Mesh and collision checks](Unreal.json) · [Dependencies](Dependencies.json)

[Inventory of all 54 assets](Catalog.csv). The original 47 environment samples retained their meshes, transforms and collision profiles. The five vehicles are in `/Game/Survivor/WorkshopAssets/Vehicles01/Maps/Lvl_Workshop_Vehicles`. All 39 vehicle package hashes match their earlier inspection. This pass did not repeat their prior PIE tests. No packaged build, interactive prop logic or density benchmark was run.
