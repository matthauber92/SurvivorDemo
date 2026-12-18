# SurvivorDemo · Phase 10 restart handoff

**Paused before Phase 11 · 17 December 2026, New York.** ChatGPT accepted 10.I at 20:51:28 EST and assigned closeout only. Do not restart monitoring or project work until the user explicitly resumes. Read [Communication.txt](../../../../../../Saved/island-graybox/Communication.txt) through the latest record. Its current assignments supersede the historical pause in [START-HERE.md](../../../../../../Saved/island-graybox/START-HERE.md).

## Last verified state

- Open project root `D:\Unreal Engine\GitHub\SurvivorDemo`. Level `/Game/IslandGraybox/Maps/Lvl_GrayBox`. Branch `island-campaign-design` at `87d1a335520adf97ac14ba024a558377cde24d58`.
- [At shutdown](../../../../../../Saved/island-graybox/Review/10.I/r1/Circuit/Returned.json), the existing editor had 436 actors, no dirty packages, no selection, no PIE and no active recorder. Capture callbacks were off. Map Check returned zero errors and warnings. [Verification](../../../../../../Saved/island-graybox/Review/10.I/r1/Review.md) covers all 537 targets in one walk and 476 matching packages.
- Recheck branch, current editor identity, loaded level, dirty packages and disk hashes before resuming. Preserve unrelated changes and Fab imports. The 34 Phase 10 additions were uncommitted at verification. A Git checkout alone cannot recover them.

## Recovery references

[Manifest](../../../../../../Saved/island-graybox/Review/10.I/r1/Manifest.csv) SHA-256 `eedd5b15d30c8165c5c591a2ae1cacd54524b61f7415a2bb862aed30f859c735`. See [evidence hashes](../../../../../../Saved/island-graybox/Review/10.I/r1/Evidence.sha256), [comparison](../../../../../../Saved/island-graybox/Review/10.I/r1/PackageComparison.csv) and [34 additions](../../../../../../Saved/island-graybox/Review/10.I/r1/Deltas.csv). The coordinator owns the Phase 10 archive and Docs/Campaign review. Consult the coordinator’s archive record for restoration.

The [Phase 08 checksum](../../../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase08-2026-12-16.zip.sha256) covers the 442-package baseline only. Rollback references in reverse dependency order are [H](../../../../../../Saved/island-graybox/Review/10.H/r1/Undo.csv), [G](../../../../../../Saved/island-graybox/Review/10.G/r1/Undo.csv), [F](../../../../../../Saved/island-graybox/Review/10.F/r1/Undo.csv), [E](../../../../../../Saved/island-graybox/Review/10.E/r1/Undo.csv) and [D](../../../../../../Saved/island-graybox/Review/10.D/r1/Undo.csv). D includes the shared materials. No rollback has been performed.

## Carry forward

[Timing](../../../../../../Saved/island-graybox/Review/10.I/r1/Delays.html) shows 21 moving hitches over 50 ms, peaking at 117.931 ms. The log recorded a console lookup warning. [Player views](../../../../../../Saved/island-graybox/Review/10.I/r1/Circuit.html) show centred avatar masking and a lateral P19 marker. Cover is nonblocking and casts no shadows. P02 has a 0.68 mm camera margin. The parked station camera recovered on first movement. The steep off-road ravine remains a hazard. Phase 11 has not started.
