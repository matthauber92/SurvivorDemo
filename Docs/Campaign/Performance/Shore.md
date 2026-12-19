# Standalone game at the shore

[1,600 sampling frames](GameFrames.csv) · [Dashboard](index.html#render)

UE 5.8.4 ran Lvl_GrayBox in an uncooked, offscreen game process, using the normal BP_GrayboxMode pawn at spawn. A separate idle editor remained open. Both processes share the device. No editor content was saved during this measurement. Confirmed 2560 × 1440 screenshots, scalability groups 2, AA 4, render scales 87% then 100%, VSync off and no explicit frame cap. Graphics profiling was enabled. No motion or full-route comparison is implied.

The 3,300-frame capture includes startup. The two fixed analysis windows use 1-based frames 1,151–1,950 and 2,501–3,300 to exclude initial loading, captures at 1,000 and 2,430, and the switch at 2,000. Average frame times were 10.205 and 11.856 ms (98.0 and 84.3 FPS over the sampled windows). Neither window exceeded 50 ms. RHI medians were 640 draw calls and 437,980 primitives drawn in each window. Primitives include multiple rendering passes and do not measure unique map triangles. Shadow depth p95 cost 4.27 and 4.20 ms. GPU p95 cost 8.82 and 9.85 ms. GPU scopes may overlap.

Always-resident geometry stayed at 3.708 MiB with 17.188 MiB requested. Normal hardware ray tracing was enabled. This spawn-only observation does not diagnose the user recording or the cost of every zone. The overall machine reached 95% GPU utilization or higher while both processes were present. Available RAM dipped under the proposed target. Evaluate packaged performance on a clean machine before budgeting new enemies.

The game launched and exited normally. Startup logged HLOD builder settings imports for the merged and instanced layers and two experimental editor Python attributes (AgentSkill and PythonTestRunner). Verify those warnings in a cooked build before release. The checks here did not change plugins, HLOD assets or project settings.

Source profiler file hash (SHA-256) cdd2b9b79f532249e414ce6fe5a6489c383098a81c6bf9d57bff00f1702e1e95
