# Lazarus  /  Workshop review  /  W.1–W.4

**21 December 2026  ·  23 exhibits  ·  Ready for art review**

Open [Review.html](Review.html) locally and drag the divider. Original is on the left. Select a station or use the arrow keys to move along the rows. The [station index](Index.jpg) follows the physical layout, with D06 reserved for the [surface diagnostic](D06.jpg). The previous review one directory up describes the original exhibits.

## Review route

1. Start at **A03** and check the [hydrant fittings and chains](Views/A03_chain.jpg). Move to the [bin hood at A04](Views/A04_rim.jpg). Look for wear that feels too strong or evenly distributed.
2. Walk around **A06**. The [rear face](Views/A06_back.jpg) and [hanging hardware](Views/A06_mount.jpg) should read as one structure. Check readability at the normal camera distance.
3. Compare the soil marks on B02–B04 and the [bezel and cage at B06](Views/B06_bezel.jpg). The lamp uses an emissive material. It has no separate light actor.
4. Compare the service pipe surfaces at C01–C03 and follow the [ivy stems at C05](Views/C05_stem.jpg) into C06. Inspect the [plantain at D02](Views/D02_close.jpg) and [birch at D05](Views/D05_crown.jpg). Toggle clay, grid and reduced meshes to separate form from paint.
5. For feedback, record station, view and what should change. Use the [inventory](Inventory.csv) to locate the mesh, material, source and shared artwork. The [close-ups](Details.jpg) collect the eight detail views.

## Changes

**W.1 · Form and topology.** Retained scale, mount points, broken parts and deliberately open plant edges. Adjusted selected profiles, board curvature, branch and leaf variation and hard creases. Resolved the four opposed-normal triangles on D05. Source GLB tests found zero degenerate or duplicate triangles, nonmanifold edges, winding conflicts, collapsed UV triangles, out-of-range UVs, opposed normals or flagged tangents. Tests cover local topology. Overlapping component assemblies and open leaf edges are intentional. No exhaustive self-intersection proof was performed.

**W.2 · UVs and texture sets.** Rebalanced stretched charts and preserved label areas. The share of surface above an 8∶1 local UV aspect ratio fell from 17.57%, 18.85% and 14.72% at A04, C05 and C06 respectively to below 0.01% each. Measurements are area-weighted on the source GLBs and rounded to two decimals. Five assets still measure above zero. D02 has the largest remainder at 3.27%, down from 6.70%. The texture layouts reuse atlas space by design. This metric alone does not certify uniform texel density or a bake-ready unwrap.

**W.3 · Surface and use.** Added vertex color variation, water and mineral staining, chipped enamel, wood grain, exposed metal, soil and vegetation variation by family. The revised assets use 19 shared layered base-color documents and 58 distinct texture maps. OpenGL normals use a flipped green channel on Unreal import. ORM stores occlusion, roughness and metallic in R, G and B. Base color and emission use sRGB. Patina controls the vertex tint. For inspection on a temporary material instance set Clay or UV_Check to 1 with the other at 0. The saved samples have both off.

**W.4 · Unreal integration.** Open `/Game/Survivor/WorkshopAssets/Maps/Lvl_Wrokshop_Assets`. The existing map references the variants under `/Game/Survivor/WorkshopAssets/PassedInitialReview`. Original workshop assets remain in their initial folders. The map was saved and reloaded, with all 23 mesh, material and texture assignments checked. Three diagnostic pots share the revised rose pot. The diagnostic grid textures remain shared with the original workshop.

| Evidence | Result |
| --- | --- |
| Editable and exported sources | 23 packed Blender scenes reopened, 23 GLBs reimported with UVs, colors and matching triangle counts. 19 Krita documents reopened, 238 paint layers in total. |
| Reopened map | 0 errors and 0 warnings on Map Check. Unit scale, imported normals, full precision UVs, vertex colors and lightmap generation settings checked on all 23. |
| Three mesh detail levels | 157,575 / 102,651 / 60,510 triangles across one instance of each asset. Forced close views in the review show where detail is lost. |
| Collision | 16 blocking props with simple shapes. Seven plants with two-sided shading and nonblocking exhibit components. Simple and complex rays and a 30 cm radius capsule sweep matched expectations for each sample. |
| Openings | Simple and complex rays passed through the bench gaps, below the blade, inside the trug and pot, along the spool bore and through the empty corner of the bend. These are point samples with surrounding static mesh actors ignored. |
| [PIE walk](PIE.jpg) | BP_InteriorSurvivor_C reached 17 of 17 aisle targets, 210.1 m of recorded travel. Final target reached at game time 124 s. No teleport or speed override. Pawn center stayed at 88.15 cm above the floor. |

[Checks.json](Checks.json) includes measured bounds errors, triangle counts, collision results and route coordinates in centimetres. The gallery captures use a fixed scene camera. The PIE image shows the live player view. Some lighting differences between capture types are expected.

## Limits and preservation

These are static exhibit checks. Review dynamic LOD transitions, plant aliasing and the hydrant chains at game distance in the intended environment. The spool and elbow use 24 and 40 simple shapes to retain clearance. Profile those in dense use. Test lightmap baking separately if required. No packaged build, frame-time benchmark, wind system, physics simulation or interaction pass was performed.

The baseline is commit `d3367e475`. The pre-pass map copy, hash manifest and editable assets are outside the repository under `D:/Unreal Engine/GitHub/SurvivorDemo-AssetWorkshop/Polish_W1-W4`. Keep the review folder beside its Views subfolder. The original workshop catalog and original map spelling are preserved.

## Initial review passed

All 23 exhibits passed initial review. Unreal moved 109 packages to PassedInitialReview and reopened the gallery. No references to the earlier Polish packages remain in the map or its revised assets. The local source snapshot is in the sibling SurvivorDemo-AssetWorkshop/Passed Initial Review directory. Live import paths remain anchored to Polish_W1-W4.
