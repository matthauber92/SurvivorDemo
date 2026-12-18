# Phases 12 and 13 · Ground and water

[Campaign tracker](index.html) · [Phase 11 review](../2026-12-18-Phase-11J/Review.html) · [Camera comparison](../../Phase-10/Camera/index.html)

## 18 December 2026 · Resumption

The team approved ground materials, blending, water, shorelines and coastal effects. Stop before Phase 14. Preserve the existing movement setup and building shells. Keep surfaces simple and easy to revise. The three read-only reviewers cover geography, geometry and traversal. The coordinator handles editor input and archive updates, with one Unreal Codex implementation thread.

The [Phase 11 recovery archive](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase11-2026-12-18.zip) contains 543 map packages and a manifest. All package hashes were checked before and after archiving. SHA-256 `4b57c3c79bfc59f30f72bf91d3853b1259d1d3eb992b2eaad30bf2fe56c8304b`. This is a level checkpoint and relies on the rest of the project.

The current pawn uses a 4 m camera. The Phase 10 study found that a closer centered view can hide the pine, lighthouse and other cues behind the pawn. Check the P02 shore slope, the station dish and the garden stair turns. The colleague's precise camera setup remains unconfirmed. If pursued later, keep the distance control independent of the perspective control. No change to either setting in these phases.


## 2026-12-18 09:24 -05:00 · 12.A · Baseline

The map has 28.27 km of ground-to-road edges. The fork study placed all 119 crossing centers within 4.56 cm of the mesh edge.

Verified the prior package hashes, clean 503-actor world and current overhead camera. The 68 terrain meshes have no UVs. The road material alone has 17 uses, so the pilot uses world coordinates and actor-local overrides. The 128 m study spans E960–1088 and S1392–1520. The candidate palette is project-owned. No Fab package was adopted. [Explore the road study](../../../../Saved/island-graybox/Review/12.A/r1/Study.html).

[Evidence](../../../../Saved/island-graybox/Review/12.A/r1/Review.md)

## 2026-12-18 09:33 -05:00 · 12.B · Ground pilot

The fork held its shape but looked too dark. The temporary trial was removed. The full pass will use lighter asphalt and a softer shoulder.

Fourteen pairs of [matched views](../../../../Saved/island-graybox/Review/12.B/r1/Compare.html) included three identical outside controls. The approaching road median brightness was only 9.22 on a 255-point scale. The three retained pilot assets have no level bindings. The 543 earlier packages are intact. The mainland and adjacent ledges will share a color field to avoid mismatched edges.

[Evidence](../../../../Saved/island-graybox/Review/12.B/r1/Review.md)

## 2026-12-18 · 12.C · Mainland

The mainland now separates olive woods, earth, slate, pale sand and faded asphalt. The fork approach brightness rose from 9.22 to 61.8. One clamped, streamed 4,096 × 2,048 color field draws on the five previous vegetation surveys, measured road and beach edges and the actual landforms. It uses no vendor content. [Compare the stages](../../../../Saved/island-graybox/Review/12.C/r1/Compare.html).

## 2026-12-18 09:52 -05:00 · 12.D · Roads and ledges

The terrain treatment now spans the mainland and 67 outcrop groups. The woodland rings are gone. The camera can still hide the outside drop at HighLip.

The scoped save changed 265 material bindings in 68 external packages. The first same-level reload returned empty terrain and the run stopped. Disk comparison confirmed all 204 actor, mesh and collision payloads were unchanged. The 68 component changes were limited to material references. A clean unload and reload restored all 503 actors with exact geometry and material checks across 76,230 vertices and 151,703 faces. No rollback or second save was necessary. Of the 41 matched views, 39 matched exactly. Six pixels changed across the two aerial views. Map Check reported zero errors and warnings. There were 27 shadow-cache notices and two deprecated query warnings. Review the fork tip and the downhill crest in motion.

[Evidence](../../../../Saved/island-graybox/Review/12.C/r1/Review.md)

## 2026-12-18 10:17 -05:00 · 12.E · Ground review

Phase 12 passed 553 targets over 5.98 km. The western fork and station road are open. Review the softened divider and HighLip drop before playtesting.

Both walks retained the 4 m camera. No recorded support or camera failures across 122,959 samples. All 376 terrain probes and all 249 sightline comparisons passed. At P02 the probe had a 0.667 mm reserve. The camera obscured the exact downhill HighLip mark in 315 of 315 tests, with a neighboring stone visible throughout. Peak moving frame outside capture windows was 38.06 ms. Sixteen fixed views matched exactly, and the plan changed in only 17 pixels. Clean Map Check. Five shadow clipmap notices appeared after PIE. [Player gallery](../../../../Saved/island-graybox/Review/12.E/r1/Walks.html) · [Surface comparisons](../2026-12-18-Phase-12E/Review.html) · [Verified 548-package checkpoint](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase12-2026-12-18.zip).

[Evidence](../../../../Saved/island-graybox/Review/12.E/r1/Review.md)
