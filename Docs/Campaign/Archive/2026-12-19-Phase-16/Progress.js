const campaign = {
  "date": "2026-12-19",
  "archive": "2026-12-19-Phase-16",
  "level": "/Game/IslandGraybox/Maps/Lvl_GrayBox",
  "branch": "island-environment",
  "head": "b61116ffb",
  "state": "Phase 16 · Team review",
  "summary": "Review western access, performance and any outstanding limits.",
  "next": "Paused for team review. Phase 17 has not started.",
  "phases": [
    [
      "01",
      "World frame",
      "Complete",
      "Established a 3 × 2 km frame including water and mountains, fixed reference cameras and the 6 km² design area.",
      "Peninsula-Construction-Plan-v3.md"
    ],
    [
      "02",
      "Terrain",
      "Complete",
      "Blocked three coasts, the northern mountain wall, terraces and the station ravine.",
      "Phase-02-Review.html"
    ],
    [
      "03",
      "Water",
      "Complete",
      "Established the sea, lower lake, reservoir and dam at distinct elevations.",
      "Phase-03-04-Review.html"
    ],
    [
      "04",
      "Routes",
      "Complete",
      "Connected roads, switchbacks and bridge. Both underground entrances end in closed recesses.",
      "Phase-03-04-Review.html"
    ],
    [
      "05",
      "Landmarks",
      "Complete",
      "Placed the wreck, village, lighthouse, housing, docks, industrial district, annex and station.",
      "Phase-05-Review.html"
    ],
    [
      "06",
      "Asylum",
      "Complete",
      "Matched the V3 exterior massing, forward dome, clock wing, glasshouse and tower in graybox.",
      "Phase-06-Review.html"
    ],
    [
      "07",
      "First playable exterior",
      "Verified",
      "Verified 23 control heights and four PIE runs. Preserved a rollback checkpoint before rescaling.",
      "Phase-07-Review.html"
    ],
    [
      "08",
      "Scale and traversal",
      "Verified",
      "Selected 60% asylum scale with a 48 m outside drive diameter. The final two PIE circuits reached all 2,659 targets over about 27.28 km including repeats.",
      "Phase-08-Final.html"
    ],
    [
      "09",
      "Campaign geography",
      "Approved",
      "Ten planning steps passed review. The map and route studies preserve alternative campaign orders. All 442 baseline packages matched.",
      "@Planning/Phase-09-Campaign-Map.html"
    ],
    [
      "10",
      "Forest cover and sightlines",
      "Complete",
      "Verified the saved cover after reopening. The 442 original packages are intact. Performance and first-time navigation need review.",
      "#next"
    ],
    [
      "11",
      "Terrain and shorelines",
      "Complete",
      "Verified the terrain after reopening. Review the station descent, garden turns and forest margins.",
      "#terrain"
    ],
    [
      "12",
      "Ground materials and blending",
      "Complete",
      "Verified roads, woodland and ledges after a clean reload. Movement tests passed 553 targets.",
      "#surface"
    ],
    [
      "13",
      "Water and shorelines",
      "Complete",
      "Seven local water assignments verified after reload. Three walks reached all 485 targets.",
      "#surface"
    ],
    [
      "13.5",
      "Shoulder camera and sightlines",
      "Complete",
      "Outdoor shoulder camera, horizon and twin-prop wreck verified in PIE.",
      "#surface"
    ],
    [
      "14",
      "Natural environment",
      "Verified",
      "Walk from the crash site to the lighthouse, climb to the lantern and return by the keeper road junction. The 15 m base leaves space beside the stairs. The basement remains a study.",
      "#nature"
    ],
    [
      "15",
      "Environmental refinement",
      "Verified",
      "Crash site and lighthouse reference area.",
      "#district"
    ],
    [
      "16",
      "World optimization and west shore",
      "Team review",
      "A regional streaming pilot, local rendering work and the approach to the western coast. Windows packaging remains partial.",
      "#regional"
    ]
  ],
  "steps9": [
    [
      "A",
      "Inventory",
      "33 measured anchors and 22 proposed locations. Three additional optional roles appear in the atlas.",
      "Review/09.0A/r1/SiteInventory.csv"
    ],
    [
      "B",
      "Fixed and flexible sites",
      "Blackpine stays separate. Preserve its theme at P07 and retain the seven existing housing blocks.",
      "Review/09.0B/r1/Review.md"
    ],
    [
      "C",
      "Road and trail network",
      "The direct 171 m Parish line hits housing. The 386 m detour via P19 and P08 needs a walk test.",
      "Planning/Phase-09-Trail-Studies.csv"
    ],
    [
      "D",
      "Safe returns",
      "Keep alternatives at the village, plant and annex alongside the Parish approach.",
      "Planning/Phase-09-Returns.csv"
    ],
    [
      "E",
      "Reservations",
      "Reserve the shore, vessel, treatment options, outpost and lab without placing new buildings.",
      "Planning/Phase-09-Sites.csv"
    ],
    [
      "F",
      "Boundaries",
      "Keep open and guided variants. Both portals stay closed. Underground pins only show ground above future sites.",
      "Planning/Phase-09-Campaign-Map.html#review"
    ],
    [
      "G",
      "Sightlines",
      "Protect the P22 vessel view and P21 bend. Sightline checks use hypothetical targets.",
      "Review/09.0A/r1/Sightlines.csv"
    ],
    [
      "H",
      "Asset ownership",
      "Keep changeable cover separate. Future Fab use requires editable copies and dependencies under /Game/SurvivorAssets.",
      "Planning/Phase-09-Campaign-Map.html#review"
    ],
    [
      "I",
      "Scenario checks",
      "Compared three opening orders and 228 road cases including 12 zero-distance controls. No new PIE walks.",
      "Planning/Phase-09-Campaign-Map.html#routes"
    ],
    [
      "J",
      "Team review",
      "Approved the planning baseline. Site labels are overlays. No new spawn, mission or playable connection was added.",
      "Planning/Phase-09-Campaign-Map.html#review"
    ]
  ],
  "steps10": [
    [
      "A",
      "Record the starting views",
      "Capture the wreck, coast, west bend, bridge, dam and asylum approach. Check the existing start, working branch and rollback point.",
      "23 views recorded. All 442 saved packages match the rollback copy. The shore start remains unchanged. See Review/10.A/r1/Views.html.",
      "Verified"
    ],
    [
      "B",
      "Test the ground first",
      "Walk the wreck bypass and both directions of the proposed shore and clinic paths on the existing ground. Flag fall risks, gaps and camera compression.",
      "3,566 m from the ordinary shore start, all five pilot paths both ways. Full camera arm and no lost ground contact. See Review/10.B/r1/Circuit.html.",
      "Verified"
    ],
    [
      "C",
      "Shape a small forest edge",
      "Use separate groups of flat-color trees, low shrubs and rock proxies between P01 and P02. Keep P22 clear and protect the way back.",
      "Saved two separate, nonblocking groups with 295 trees, 74 shrubs and nine rocks. The original 442 packages still match.",
      "Complete"
    ],
    [
      "D",
      "Compare open and guided travel",
      "Keep an inland route to P04 or P05. Compare direct discovery with a shore-first approach. Use a temporary sightline marker for the proposed vessel.",
      "Reopened and walked 130/130 targets with both groups visible. Guided retained for regional trials. Open has fixed views only.",
      "Verified"
    ],
    [
      "E",
      "Connect the western district",
      "Extend accepted cover toward P21, P06 and the housing detour. Keep the relief and police turns readable.",
      "Added four removable groups with 442 firs, 42 shrubs and 7 stones. After reopening, the normal pawn reached 176/176 targets over 4,093 m. Housing detour measured 385.59 m out and 385.46 m back.",
      "Verified"
    ],
    [
      "F",
      "Frame the lake and east coast",
      "Group forest and rock silhouettes around the village, plant, cargo road and lake. Keep roads and bridge approaches open.",
      "Added 616 firs, 56 shrubs and 25 stones. Reopened and walked 6,422.76 m through the village, cargo apron, plant loop and both bridge directions. Reached 459/459 targets.",
      "Verified"
    ],
    [
      "G",
      "Shape the upper slopes",
      "Break up forest edges along the switchbacks and station ravine. Protect the annex loop and military approach study.",
      "Added 1,026 firs, 96 shrubs and 108 stones in six groups. Reached 669/669 over 6,916.17 m including both dam directions, the annex loop, P11 and both directions on the switchbacks.",
      "Verified"
    ],
    [
      "H",
      "Test the asylum reveal",
      "Compare the pier, lake bridge, dam and final bends against the V3 silhouette. Adjust screening only.",
      "Eight new groups added 2,291 firs, 94 shrubs and 66 rocks. All 476 package hashes checked. At the village lane ten sampled landmark rays dropped to zero. Both bridge ends and the center retain all ten.",
      "Verified"
    ],
    [
      "I",
      "Verify the saved result",
      "Reopen the level, use the existing pawn, repeat affected routes and inspect collision, camera, performance and package changes.",
      "Normal pawn reached 537/537 targets in 7.57 km with a full 4 m arm. Both Map Checks returned 0 errors and 0 warnings. All 26 matched views survived reopening unchanged.",
      "Verified"
    ],
    [
      "J",
      "Archive and review",
      "Update the tracker and attach the evidence, decisions and rollback reference. Keep unresolved routes visible.",
      "The dated packet contains the route map, before and after images, change log, timing data, package hashes and rollback list. Paused before Phase 11.",
      "Complete"
    ]
  ],
  "acts": [
    [
      "I",
      "Stranded",
      "Wreck → missing vessel → stabilization → first safe zone",
      "C04 · P01–06 · P21–22",
      "The shore start, crash bypass and both treatment approaches were walked. First-time discovery and vessel boarding remain unresolved.",
      "Draft"
    ],
    [
      "II",
      "The Forgotten Island",
      "Residential search → police records → evacuation trail",
      "C06 · P07–10 · P19",
      "The western housing detour passed both ways. The direct route remains blocked. The western cue is lateral and the proposed church marker can be hidden by the centered character.",
      "Draft"
    ],
    [
      "III",
      "Isolation",
      "Power station → shipping docks → lighthouse → restricted access",
      "C05 · C10–12 · C24 · NE-2",
      "Village, cargo apron, plant return and both bridge directions were walked. Outer berths and travel during a closure remain separate questions.",
      "Draft"
    ],
    [
      "IV",
      "The Lazarus Program",
      "Military records → human trials → recovery research → headquarters",
      "P11–16 · C14",
      "The P11 approach and annex loop passed on foot. Both tunnel mouths remain closed and the underground HQ has no verified elevation.",
      "Draft"
    ],
    [
      "V",
      "Ground Zero",
      "Admission → wards → surgery → isolation → basement",
      "C15–19 · C22 · P17",
      "The exterior approach and drive were walked to the closed entry. Preserve the 48 m drive and reserve interior circulation for later.",
      "Draft"
    ],
    [
      "VI",
      "The Point of No Return",
      "Research → communications → denied evacuation → containment → return",
      "P16–18 · NE-2 · C20",
      "The road to the station was walked uphill and downhill. Dish visibility varies by bend. Signal and underground links remain ideas.",
      "Draft"
    ],
    [
      "VII",
      "Operation Lazarus",
      "Repeat expeditions and research toward a cure",
      "P06 · P13 · S-1 · E-2",
      "Compare different return distances before committing to permanent safehouses. No endgame systems are implemented by this plan.",
      "Draft"
    ]
  ],
  "decisions": [
    [
      "Open",
      "Recurring hitches",
      "The final walk had 21 moving intervals over 50 ms. Profile these before declaring performance acceptable. The cadence alone cannot establish a cause."
    ],
    [
      "Open",
      "Station slope and camera",
      "The road is clear, but the bank drops nearly 12 m off the marked line. Looking up 15° while parked near the approach compressed the camera to 3.45 m until movement resumed."
    ],
    [
      "Reviewed",
      "Camera distance and framing",
      "The 91 static reconstructions from 13 poses support keeping the current pawn. A centered short arm hides cues behind the character. Shoulder framing reveals them on direct approach, while the 70° lens can crop the return pine and lighthouse."
    ],
    [
      "Trial",
      "Guided forest retained",
      "The final map uses removable groups. Keep an open alternative available for playtests. A blind route test is still needed."
    ],
    [
      "Adopted",
      "Preserve the Phase 08.12 exterior",
      "Keep building geometry, the separate Parish map and current shore start intact during the cover study."
    ],
    [
      "Adopted",
      "Protect editable assets",
      "Copy selected Fab assets and required dependencies, relink and audit references before relying on a copy. Keep originals unchanged."
    ],
    [
      "Open",
      "Open world or guided paths",
      "Compare both versions at the southwest pilot. Track first turn, missed cues, return time and camera obstruction."
    ],
    [
      "Open",
      "Which treatment location works?",
      "Preserve P04 and flatter P05 until an approach, usable pad and return have been tested."
    ],
    [
      "Open",
      "How much does a closed dam cost?",
      "Cargo to annex grows from 1,866 to 3,612 m in the model. Walk the inferred joins and last approaches before tuning travel."
    ],
    [
      "Deferred",
      "Campaign pressure and perspective",
      "The revised draft uses individual infection as the deadline. Consumables and indoor camera changes remain design options. No gameplay work is authorized."
    ],
    [
      "Deferred",
      "Foot placement on the beach",
      "In both PIE runs one foot appears slightly above the shore slope at P02 while the character is standing. Check the pose on the final surface."
    ],
    [
      "Open",
      "Keep cues visible around the character",
      "Straight-on views can put the pawn over the lone pine or lighthouse. A second offset cue could help. Leave the low camera turn at the shore clear."
    ],
    [
      "Open",
      "Review P02 uphill framing",
      "The 8° uphill pose left about 0.68 mm beyond the nominal camera probe radius. Preserve clear ground and retest camera pitches before adding shore detail."
    ]
  ],
  "history": [
    [
      "2026-12-19",
      "Phase 16 · West shore and performance",
      "Check the development build, return route and package changes.",
      "2026-12-19-Phase-16"
    ],
    [
      "2026-12-18",
      "Phase 15 · Environmental refinement",
      "Review the wreck, coast, woodland, roads, lighting and tower walk.",
      "2026-12-18-Phase-15"
    ],
    [
      "2026-12-18",
      "Phase 14 · Wreck to lighthouse",
      "Review the shape of the headland, lighthouse circulation, stair camera and optional basement before more work.",
      "2026-12-18-Phase-14"
    ],
    [
      "2026-12-18",
      "Phase 13.5G · Investigation flight",
      "Review the new wreck and the routes around both wings.",
      "2026-12-18-Phase-13.5G"
    ],
    [
      "2026-12-18",
      "Phase 13.5 · Camera and horizon",
      "Walk the island with the saved shoulder camera and review sightlines.",
      "2026-12-18-Phase-13.5F"
    ],
    [
      "2026-12-18",
      "Phase 13 · Water and shorelines",
      "Compare the seven water surfaces, revised breakers and player views on the saved map.",
      "2026-12-18-Phase-13E"
    ],
    [
      "2026-12-18",
      "Phase 12 · Ground and road surfaces",
      "See the trial and final surfaces, both walks and the reload check.",
      "2026-12-18-Phase-12E"
    ],
    [
      "2026-12-18",
      "Phase 11 · Terrain and shorelines",
      "Compare 67 new terrain groups, explore the PIE routes and review the camera and timing findings.",
      "2026-12-18-Phase-11J"
    ],
    [
      "2026-12-17",
      "Phase 10 · Forest and sightlines",
      "The guided version is saved. View the final walk, before and after comparisons and the package inventory.",
      "2026-12-17-Phase-10J"
    ],
    [
      "2026-12-17",
      "Southwest pilot at 10.D",
      "Saved the shared forest and removable guidance. The regional rollout awaits team review.",
      "2026-12-17-Phase-10D"
    ],
    [
      "2026-12-16",
      "Phase 09 approved",
      "The team accepted the ten-step planning atlas. Preserve both exploration variants and keep construction paused.",
      "2026-12-16-Phase-09"
    ]
  ],
  "later": "Building changes, gameplay and final lighting remain separate.",
  "pilot": "2026-12-17-Phase-10D",
  "preview": "Views/PIE-D-81.png",
  "cover": "2026-12-17-Phase-10J",
  "steps11": [
    [
      "A",
      "Performance baseline",
      "Verify a complete recovery copy. Repeat a matched normal-pawn route with captures disabled.",
      "The 1,731 m no-capture walk passed 128/128 targets. Five moving frames lasted 102–118 ms. The recurring delay needs profiling.",
      "Verified"
    ],
    [
      "B",
      "Terrain audit",
      "Map elevation, slope and shoreline differences against V3 and current protected routes.",
      "The terrain audit verified all 23 elevation controls and screened 29 candidate areas. One ridge conflicts with 13 station sightlines. Use the alternative farther east.",
      "Verified"
    ],
    [
      "C",
      "Mountain silhouettes",
      "Shape the northern skyline and add depth to the station ravine.",
      "Six groups shape the mountain skyline and station ravine. The 5.08 km PIE walk reached all 592 targets and all 48 collision probes passed.",
      "Verified"
    ],
    [
      "D",
      "Coastal transitions",
      "Break up the outer shore with rock formations and beach shelves.",
      "Eight new groups shape the coast and cove. The pawn walked 9.10 km through all 327 targets, including both sandy shoulders, both cargo berths and the wreck bypass.",
      "Verified"
    ],
    [
      "E",
      "Lake and dam",
      "Refine reservoir, lake banks and dam abutments.",
      "Six groups shape the reservoir, western dam foot and lake banks. Two starts covered all 317 planned points. The 128-target quiet repeat also passed.",
      "Verified"
    ],
    [
      "F",
      "Road integration",
      "Taper the edges of exposed roads into their slopes and give junctions a readable shoulder.",
      "Twelve tapered roadside formations now follow station and western bends. All 496 earlier packages are unchanged. Both directions passed in 11.J.",
      "Verified"
    ],
    [
      "G",
      "Forest floor",
      "Shape low ground beneath existing woodland and along clearings.",
      "Thirteen groups add roughly two hectares of low terrain at woodland margins. Static checks found continuous support across 13 potential crossings.",
      "Verified"
    ],
    [
      "H",
      "Asylum grounds",
      "Tie the outer terrace into the reservoir slopes and frame the garden approaches.",
      "Ten removable groups shape the asylum’s lower rock terraces and upper banks. The 48 m drive, garden center and all 102 campus elements remain unchanged.",
      "Verified"
    ],
    [
      "I",
      "Natural boundaries",
      "Use broken edge relief to show hazards and guide exploration.",
      "Twelve new ledges mark all 35 remaining roadside gaps. All 150 cross sections have visible cues. Along the road, sight of the precise marker improved from 222 to 291 of 300 views.",
      "Verified"
    ],
    [
      "J",
      "Final verification",
      "Reopen the saved landscape, test affected approaches, check frame timing and verify changes.",
      "Phase 11 is complete. The saved level has 67 new terrain groups. Four normal-pawn walks covered 22.10 km and reached 1,798 of 1,798 targets. Start your review at the HighLip descent and the garden stair turns.",
      "Verified"
    ]
  ],
  "terrainBook": "2026-12-18-Phase-11J",
  "surface": [
    [
      "12.A",
      "Baseline",
      "Verify the recovery copy, material slots, terrain data and camera assumptions.",
      "The map has 28.27 km of ground-to-road edges. The fork study placed all 119 crossing centers within 4.56 cm of the mesh edge.",
      "Verified"
    ],
    [
      "12.B",
      "Ground pilot",
      "Check a limited sample against the saved terrain in matched views.",
      "The fork held its shape but looked too dark. The temporary trial was removed. The full pass will use lighter asphalt and a softer shoulder.",
      "Verified"
    ],
    [
      "12.C",
      "Mainland",
      "Blend earth, woodland margins, stone and pale sand.",
      "The mainland now separates olive woods, earth, slate, pale sand and faded asphalt. The fork approach brightness rose from 9.22 to 61.8.",
      "Verified"
    ],
    [
      "12.D",
      "Roads and ledges",
      "Preserve junctions and highlight the outer edge of the station road.",
      "The terrain treatment now spans the mainland and 67 outcrop groups. The woodland rings are gone. The camera can still hide the outside drop at HighLip.",
      "Verified"
    ],
    [
      "12.E",
      "Ground review",
      "Reopen, compare geometry, verify routes and archive the saved result.",
      "Phase 12 passed 553 targets over 5.98 km. The western fork and station road are open. Review the softened divider and HighLip drop before playtesting.",
      "Verified"
    ],
    [
      "13.A",
      "Water survey",
      "Confirm the three water levels and safe shore margins.",
      "All seven water surfaces matched their saved shapes and material slots. The sea, lake and reservoir remain at 0, 6 and 46 m.",
      "Verified"
    ],
    [
      "13.B",
      "Water pilot",
      "Check depth, contrast and cost on a representative section.",
      "The revised preview separates the four falls and adds broken foam at exposed rock. The cove and docks remain sheltered.",
      "Verified"
    ],
    [
      "13.C",
      "Water bodies",
      "Distinguish coastal and inland water and keep landings visible.",
      "Seven actor packages now use the approved water materials. The reload preserved all 860 water-actor vertices, 1,450 faces, slot IDs and collision settings.",
      "Verified"
    ],
    [
      "13.D",
      "Water edges",
      "Test restrained shoreline effects against beaches, rocks and structures.",
      "The saved map shows broken surf at exposed rock, quiet docks and four distinct patches of foam below the spillway.",
      "Verified"
    ],
    [
      "13.E",
      "Review and pause",
      "Reopen, check affected routes and preserve the final comparison.",
      "Ground and water passes complete. Three shore starts reached 485 targets over 9.74 km. Review the visible sea edge, P02 camera clearance and the station descent.",
      "Verified"
    ],
    [
      "13.5A",
      "Shoulder camera",
      "Keep Blackpine’s outdoor framing and GrayBox’s movement and controller.",
      "The saved shoulder camera matches Blackpine at 185 cm back, 65 cm right and 45 cm up with a 70° field of view. The GrayBox controller, 600 cm/s speed and spawn are unchanged.",
      "Verified"
    ],
    [
      "13.5B",
      "Scale",
      "Judge distances and approach widths at eye level.",
      "Ten house shells span 14–25 m in length and 8–12 m in depth. The admissions drive measures 48 m across. Keep the current scale and check silhouettes from the road.",
      "Verified"
    ],
    [
      "13.5C",
      "Sightlines",
      "Identify which views should stay open as vegetation increases.",
      "At 136 earlier poses, 1,678 of 2,057 previously framed samples fit the shoulder camera. Preserve the partial wreck view at the fork and the stronger view from the apron.",
      "Verified"
    ],
    [
      "13.5D",
      "Route clearance",
      "Check the western shore, station bends and the recovery from the uphill look.",
      "Of the 1,678 samples in frame, 600 reached the subject, 131 hit cover first and 947 met another surface. The shoulder by the station bend still needs a live descent check.",
      "Verified"
    ],
    [
      "13.5E",
      "Sea horizon",
      "Extend the view offshore and preserve every playable edge.",
      "An offshore water surface now fills the gaps beside the cliffs. After reloading, the gap at the pier measured 0.23 px, down from 13.23 px. The new surface has no collision and leaves the playable shore unchanged.",
      "Verified"
    ],
    [
      "13.5F",
      "Final review",
      "Verify saved settings, normal travel speed, routes and the return to a clean editor.",
      "All 842 targets passed over 10.47 km of PIE travel. The west route covered 2.07 km, the campus route 4.29 km and the station route 4.11 km. The fresh spawn and all four exits confirmed 600 cm/s. Review the drop on the station bend and the clock from the terrace.",
      "Verified"
    ],
    [
      "13.5G",
      "Aircraft wreck",
      "Match a small investigation team and retain the west approach.",
      "A 15.2 m twin prop replaces the 74 m transport. All 94 checkpoints passed on the 1.33 km walk at normal speed. The aircraft becomes recognizable near the last grove.",
      "Verified"
    ]
  ],
  "surfaceBook": "2026-12-18-Phase-13E",
  "nature": [
    [
      "14.1",
      "Asset selection",
      "Check the four packs, their dependencies and gaps in the set.",
      "Reviewed 3,482 assets in four packs. Two silver firs, a low fern, an angular rock and three soil textures are the leading candidates. The initial estimate covers 41 project packages and 18 engine references. No assets changed.",
      "Verified"
    ],
    [
      "14.2",
      "Performance baseline",
      "Repeat all 94 targets at normal speed. Preserve the partial run and measure existing terrain and tower dimensions.",
      "94/94 targets and 15/15 holds. Moving wall p95 was 9.28 ms overall and 9.20 ms in the pilot. No ground or camera faults. Existing shaft tapers from 10.70 m to 6.56 m.",
      "Verified"
    ],
    [
      "14.3",
      "Crash clearing",
      "Test the 250 m clearing with a low granite shoulder, a wooded notch and two open exits. Compare V4 and the shoulder views.",
      "Both pilot walks passed. The granite shoulder breaks the line to the tower at 56 m. The beacon returns by 70 m. Blend the ground at the 115 m join in the next vegetation passes.",
      "Verified"
    ],
    [
      "14.4",
      "Forest canopy",
      "Break up district tree lines and preserve glimpses of the lighthouse through the firs.",
      "Added 2,719 firs across 22 groups. The normal pawn reached 94 targets with zero floor or camera faults. The beacon still reappears after the first turn.",
      "Verified"
    ],
    [
      "14.5",
      "Understory",
      "Layer woodland margins with ferns, shrubs and fallen timber. Keep both sides of the notch passable.",
      "Checked 4,274 ground contacts and 117 paired views after reopening. Verified the low cover against 14 recorded routes. No new collision or live walk in this pass.",
      "Verified"
    ],
    [
      "14.6",
      "Rock and relief",
      "Connect the rocky shelf trail. Compare lighthouse width, stairs and an optional B1 reserve. Retain mountain and station bend work.",
      "The saved route and tower passed reload checks. The mock-up passed a two-way PIE walk. The complete trip through the permanent level is scheduled for 14.9.",
      "Verified"
    ],
    [
      "14.7",
      "Coast",
      "Blend the headland and tower base into existing rock. Ease transitions between sand, cliffs and water.",
      "Eleven coastal groups saved and reopened. Replaced four sets of steep cliff stones with 15 broader ledges. No changes to water or roads.",
      "Verified"
    ],
    [
      "14.8",
      "Overgrowth",
      "Bring vegetation to road edges and abandoned sites outside buildings.",
      "Twenty-three groups and 3,542 nonblocking plant placements survived reload. The inbound taper remains visible near the first terrain join.",
      "Verified"
    ],
    [
      "14.9",
      "Navigation",
      "Walk the entire lighthouse trail both ways. Check the beacon, bends and alternate returns separately from the timed route.",
      "784 targets, 136 photo stops and 3,228 m. All 54 camera retractions recovered. The turn during descent needs a camera comfort review.",
      "Verified"
    ],
    [
      "14.10",
      "Final verification",
      "Reopen, walk, compare performance and verify the project can use its own copies.",
      "94/94 targets, 15/15 photos. Zero map errors or warnings. The 669-package checkpoint and 41 original pack files passed the hash check.",
      "Verified"
    ]
  ],
  "natureBook": "2026-12-18-Phase-14",
  "planningArchive": "2026-12-16-Phase-09",
  "district": [
    [
      "15.1",
      "Trail and stair visibility",
      "Connect the worn tread at 109–115 m. Improve descent cues and examine the upper landing.",
      "Connected the worn path, marked 198 stair edges and covered the upper joint. All 3,395 floor checks and 994 tower checks passed on reload.",
      "Verified"
    ],
    [
      "15.2",
      "Overcast atmosphere",
      "Create a clouded coastal sky with readable ridges, restrained fog, natural fill and a distant beacon.",
      "Added a storm sky, coastal haze and amber lantern. Four live shore views and 128 collision sweeps passed. Recheck the dark tower turn in motion.",
      "Verified"
    ],
    [
      "15.3",
      "Terrain transitions",
      "Blend the crossing, trail shoulders, granite toes and apron into the existing slopes.",
      "Softened the wreck apron and trail cutoffs. The distant control matched pixel for pixel and all 292 route contacts held.",
      "Verified"
    ],
    [
      "15.4",
      "Cliffs and ridges",
      "Break up steep planar faces and reconcile the ledges and mountain silhouettes with their surroundings.",
      "Joined the rock shelf and refined its silhouette. Added five coastal groups. All 422 rock checks, 285 shore samples and 23 sightlines passed.",
      "Verified"
    ],
    [
      "15.5",
      "Coastal margins",
      "Soften beach, water and rock contacts. Keep the surface datum, landing and original coast intact.",
      "Blended exposed cliff faces and added a wet sand margin with 193 stones. All 5,180 bank samples and 285 near-water controls matched.",
      "Verified"
    ],
    [
      "15.6",
      "Woodland and concealment",
      "Build varied stands around clearings. Preserve landmark reveals and shoulder clearance in both directions.",
      "Planted 662 firs, 793 ferns and 556 tuft groups. The wreck overlook and 70 m beacon view remain clear. At 370 m the player needs to turn.",
      "Verified"
    ],
    [
      "15.7",
      "Road weathering",
      "Add worn edges, irregular patches and drainage detail to road surfaces without changing travel grades.",
      "Weathered approach and service roads. A second pass blended gravel across 986 edges. All 1,811 road samples held.",
      "Verified"
    ],
    [
      "15.8",
      "Abandoned roads",
      "Use sparse stranded vehicles and broken barriers to suggest an interrupted evacuation. Leave bypasses usable.",
      "Placed two original abandoned vehicles, a suitcase and a broken barricade. All eight tires and eight prop supports are grounded. Both travel lanes remain open.",
      "Verified"
    ],
    [
      "15.9",
      "Wreck and lighthouse",
      "Compare the views with V2 and V4. Refine the damaged prop plane, approach and the relationship between warm landmarks and cold terrain.",
      "Weathered the wreck and lighthouse, marked the aircraft entrance and added local light at the upper stairs. Saved and reopened cleanly.",
      "Verified"
    ],
    [
      "15.9A",
      "Road shimmer",
      "Compare the moving asphalt and a settled camera on the wagon approach. Preserve repairs and road edges.",
      "The revised asphalt retains the cracks with 34% less fine contrast nearby and 22% less in the distance during movement.",
      "Verified"
    ],
    [
      "15.9B",
      "Ray tracing",
      "Measure always-resident and requested geometry. Identify costly assets and check visual tradeoffs.",
      "The warning did not recur. Always-resident geometry held at 41.54 MiB in PIE and 3.71 MiB at the standalone spawn.",
      "Verified"
    ],
    [
      "15.9C",
      "System stability",
      "Sample RAM, graphics temperature, clock and thermal limits. Check hardware events after the run.",
      "Both DIMMs report 6000 MT/s. Sampled GPU peak 62.17 °C. No thermal slowdown or hardware error event observed.",
      "Measured"
    ],
    [
      "15.9D",
      "Rendering",
      "Capture frame stages, scene complexity, shadows and lighting at representative views.",
      "PIE p95 was 1,172 draw calls and 1.22 million drawn primitives. Peak cost varies with resolution and shadows.",
      "Verified"
    ],
    [
      "15.9E",
      "World streaming",
      "Compare first and repeat travel, unloading and the keeper road turn.",
      "No repeated 50 ms hitch. Only persistent-level actors appeared in PIE. Cell load and unload performance remains unproven.",
      "Measured"
    ],
    [
      "15.9F",
      "Memory",
      "Check working set, commit, available RAM, texture residency and recovery after play.",
      "System RAM missed the 6 GiB goal. All four 33–36 ms intervals in the filtered pilot coincided with garbage collection.",
      "Measured"
    ],
    [
      "15.9G",
      "Gameplay headroom",
      "Compare standalone and PIE costs. Flag limits before adding gameplay.",
      "At the shore, frame p95 left 2.94 ms at 87% and 1.73 ms at full scale before the 60 FPS budget.",
      "Measured"
    ],
    [
      "15.10",
      "Walk and verify",
      "Reopen and test the same routes and checkpoint views. Verify packages, dependencies, timing and rollback, then pause for team review.",
      "The 3.23 km route passed all 784 waypoints and 142 views. The separate 94-stop benchmark passed. Neither run had a moving interval above 50 ms. Paused for team review.",
      "Verified"
    ]
  ],
  "districtBook": "2026-12-18-Phase-15",
  "regional": [
    [
      "16.1",
      "Performance baseline",
      "Recheck the preserved level, route timings, camera and configuration before editing.",
      "The Phase 15 checkpoint and current level agree. Preserved the original camera, player start and metrics.",
      "Verified"
    ],
    [
      "16.2",
      "World Partition",
      "Identify what keeps regional actors resident and what can safely load near the player.",
      "World Partition is enabled. None of the 568 runtime actors or 78 editor-only actors used proximity loading.",
      "Verified"
    ],
    [
      "16.3",
      "Static geometry",
      "Test local conversion on a small set of stationary geometry. Compare appearance, collision and cost.",
      "The static mesh trial showed no proven saving. The working map keeps the dynamic fragments.",
      "Original retained"
    ],
    [
      "16.4",
      "Regional streaming",
      "Demonstrate actual unloading and return in a pilot area. Keep roads, terrain and key sightlines intact.",
      "Enabled proximity loading on one nonblocking group of 85 ferns and 2,800 mesh triangles by the plane.",
      "Verified"
    ],
    [
      "16.5",
      "Foliage",
      "Measure repeated meshes and tune instancing or distance culling within the pilot area.",
      "Limited distant rendering on one group of 495 ferns. Tree silhouettes, group placement and all collision are unchanged.",
      "Verified"
    ],
    [
      "16.6",
      "Rendering and stalls",
      "Compare shadows, memory, garbage collection and ray tracing under matched conditions.",
      "Minimizing the live editor more than doubled the uncooked game FPS at the same spawn. Kept existing shadows and project settings.",
      "Measured"
    ],
    [
      "16.7",
      "Readability",
      "Check gravel, propeller edges, stair turns, the coastal silhouettes and the first lantern glimpse.",
      "Reworked five worn propeller tips, the low cover at the coast approach and the upper stair landing light.",
      "Verified"
    ],
    [
      "16.8",
      "West shore",
      "Extend the environment from the crash site toward P02. Stop on dry ground. Leave the vessel and caves for later.",
      "Added a 343 m trail from the wreck to the western shore. The normal pawn walked to the dry turnaround and back to the wreck.",
      "Verified"
    ],
    [
      "16.9",
      "Packaged test",
      "Test the map in an isolated Development build and report the actual camera, resolution, settings and any limits.",
      "The Windows Development build ran on the installed UnrealGame runtime. Native project packaging and a clean exit remain unverified.",
      "Partial"
    ],
    [
      "16.10",
      "Recheck and preserve",
      "Reopen the map, retrace the routes and compare the new package set with Phase 15. Stop before Phase 17.",
      "Three walks reached all 1,087 targets. Review the west fork and upper stair camera before Phase 17.",
      "Verified in PIE"
    ]
  ]
};
