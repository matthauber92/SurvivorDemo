"""Bake the two-handed axe interaction from the Fab demo's captured performances."""

import math

import unreal as ue


FOLDER = "/Game/Survivor/Weapons/Melee/Animations"
SOURCE = "/Game/Fab/MeleeComboFullSet/Animations/Axe"
ZOMBIE = "/Game/Survivor/Zombies/Animations/HitReactions"
FPS = 30
FRAMES = 120
CONTACT = 0.76
EXTRACTION = 82 / FPS
V = ue.Vector
LOCAL = ue.AnimPoseSpaces.LOCAL
WORLD = ue.AnimPoseSpaces.WORLD
pose_api = ue.AnimPoseExtensions
options = ue.AnimPoseEvaluationOptions()
assets = ue.EditorAssetLibrary


def smooth(x):
    x = min(1.0, max(0.0, x))
    return x * x * (3.0 - 2.0 * x)


def pose(clip, t):
    return pose_api.get_anim_pose_at_time(clip, min(max(t, 0), clip.sequence_length), options)


def joint(p, bone, space=LOCAL):
    return pose_api.get_bone_pose(p, bone, space)


def blend(a, b, weight):
    return ue.MathLibrary.t_lerp(a, b, weight)


def create_clip(name, skeleton):
    path = FOLDER + "/" + name
    if assets.does_asset_exist(path):
        return ue.load_asset(path)
    factory = ue.AnimSequenceFactory()
    factory.set_editor_property("target_skeleton", skeleton)
    return ue.AssetToolsHelpers.get_asset_tools().create_asset(name, FOLDER, ue.AnimSequence, factory)


def mark_phases(sequence):
    lib = ue.AnimationLibrary
    track = "Finisher phases"
    if track in map(str, lib.get_animation_notify_track_names(sequence)):
        lib.remove_animation_sync_markers_by_track(sequence, track)
    else:
        lib.add_animation_notify_track(sequence, track)
    for phase, start in [("Preparation", 0.), ("Impact", CONTACT), ("Resistance", 1.2),
                         ("Anticipation", 2.48), ("Extraction", EXTRACTION), ("Recovery", 3.2)]:
        lib.add_animation_sync_marker(sequence, phase, start, track)


def store_keys(clip, tracks):
    controller = clip.controller
    controller.open_bracket("Bake paired axe performance")
    try:
        controller.set_frame_rate(ue.FrameRate(FPS, 1), False)
        controller.set_number_of_frames(ue.FrameNumber(FRAMES), False)
        existing = set(map(str, ue.AnimationLibrary.get_animation_track_names(clip)))
        for name, transforms in tracks.items():
            if name not in existing:
                controller.add_bone_curve(name, False)
            assert controller.set_bone_track_keys(
                name, [v.translation for v in transforms], [v.rotation for v in transforms],
                [v.scale3d for v in transforms], False
            ), name
    finally:
        controller.close_bracket()


def player_samples(t, idle, swing, extraction):
    if t < .18:
        return pose(idle, .25), pose(swing, .10 + .11 * t / .18), smooth(t / .18)
    if t < CONTACT:
        source_time = .21 + (.594 - .21) * (t - .18) / (CONTACT - .18)
        p = pose(swing, source_time)
        return p, p, 0
    if t < 1.20:
        # Arrest the downswing at contact. Blend into the cinematic grasp, without its approach.
        return pose(swing, .594), pose(extraction, 1.40), smooth((t - .83) / .37)
    if t < 2.48:
        source_time = (42 + 14 * smooth((t - 1.20) / 1.28)) / FPS
    elif t < EXTRACTION:
        # Frames 56-60 load the shoulders. Keep the hand-to-blade chain locked here.
        source_time = (56 + 4 * ((t - 2.48) / (EXTRACTION - 2.48)) ** 2) / FPS
    elif t < 3.06:
        source_time = (60 + 10 * (t - EXTRACTION) / (3.06 - EXTRACTION)) / FPS
    else:
        source_time = (70 + 24 * smooth((t - 3.06) / .94)) / FPS
    p = pose(extraction, source_time)
    return p, pose(idle, .25 + max(0, t - 3.20)), smooth((t - 3.27) / .73)


def original_tracks(idle, swing, extraction, reference):
    target = set(map(str, pose_api.get_bone_names(pose(reference, 0))))
    names = [str(n) for n in ue.AnimationLibrary.get_animation_track_names(swing) if str(n) in target]
    tracks = {n: [] for n in names}
    for frame in range(FRAMES + 1):
        t = frame / FPS
        a, b, w = player_samples(t, idle, swing, extraction)
        for n in names:
            first = joint(a, n)
            tracks[n].append(blend(first, joint(b, n), w) if w else first)
        load = smooth((t - 1.35) / .65) * (1 - smooth((t - EXTRACTION) / .22))
        recoil = smooth((t - EXTRACTION) / .30) * (1 - smooth((t - 3.30) / .50))
        # Shift weight towards the rear support leg as it lands. The foot IK
        # below keeps the front support fixed during this pelvis translation.
        offset = V(0, -1.4 * load - 7.5 * recoil, -2.0 * load - 3.5 * recoil)
        parent = joint(a, "pelvis", WORLD).rotation * joint(a, "pelvis").rotation.inversed()
        tracks["pelvis"][-1].translation += parent.inversed().rotate_vector(offset)
        if EXTRACTION < t < 3.94:
            # Keep the hip recoil, but take out the cinematic's final over-the-
            # shoulder turn. Otherwise the right shoulder crosses the weapon path.
            span = joint(a, "upperarm_r", WORLD).translation - joint(a, "upperarm_l", WORLD).translation
            turn = math.degrees(math.atan2(-span.y, -span.x))
            correction = -max(0., turn - 48.) * (1 - w) * (1 - smooth((t - 3.55) / .39))
            for bone, share in (("pelvis", .46), ("spine_01", .25), ("spine_02", .17), ("spine_03", .12)):
                basis = joint(a, bone, WORLD).rotation * joint(a, bone).rotation.inversed()
                yaw = ue.Rotator(yaw=correction * share).quaternion()
                key = tracks[bone][-1]
                key.rotation = basis.inversed() * yaw * basis * key.rotation
        protract = smooth((t - EXTRACTION + .18) / .18) * (1 - smooth((t - 3.86) / .14))
        if protract:
            def posed(bone, space):
                return blend(joint(a, bone, space), joint(b, bone, space), w)
            span = posed("upperarm_r", WORLD).translation - posed("upperarm_l", WORLD).translation
            forward = unit(V(span.y, -span.x, 0))
            for suffix, lead in (("r", 3.5), ("l", 6.5)):
                bone = "clavicle_" + suffix
                clavicle = posed(bone, WORLD)
                ray = posed("upperarm_" + suffix, WORLD).translation - clavicle.translation
                swing_q = ue.MathLibrary.quat_find_between_vectors(ray, ray + forward * (lead * protract))
                basis = clavicle.rotation * posed(bone, LOCAL).rotation.inversed()
                key = tracks[bone][-1]
                key.rotation = basis.inversed() * swing_q * basis * key.rotation
    return tracks


def unit(v):
    return v / max(v.length(), .00001)


def fitted_orientation(p, desired, previous, pivot, offsets):
    # Rotate the rigid axe about its contact point until BOTH wrists are within
    # their reach envelopes. Each elbow then has a real solution on its pole plane.
    limits = []
    for side in ("r", "l"):
        shoulder, elbow, wrist = [joint(p, n + side, WORLD).translation
                                  for n in ("upperarm_", "lowerarm_", "hand_")]
        a, b = (elbow - shoulder).length(), (wrist - elbow).length()
        radii = [math.sqrt(a*a + b*b - 2*a*b*math.cos(math.radians(angle)))
                 for angle in (80, 152)]
        limits.append((shoulder, *radii))

    def error(q):
        cost = .003 * math.degrees(q.angular_distance(desired))**2
        if previous:
            cost += .075 * math.degrees(q.angular_distance(previous))**2
        for offset, (shoulder, inner, outer) in zip(offsets, limits):
            d = (pivot + q.rotate_vector(offset) - shoulder).length()
            cost += 18 * max(inner - d, d - outer, 0.)**2
        return cost

    best = previous if previous is not None else desired
    score = error(best)
    for step in (18, 8, 3, 1):
        turns = [ue.Rotator(roll=r, pitch=pitch, yaw=y).quaternion()
                 for s in (step, -step) for r, pitch, y in ((s,0,0),(0,s,0),(0,0,s))]
        for _ in range(7):
            candidates = [q * best for q in turns]
            candidate = min(candidates, key=error)
            value = error(candidate)
            if value >= score:
                break
            best, score = candidate, value
    return best


def torso_capsules(mesh):
    capsules = []
    for body in ue.ObjectIterator(ue.BodySetup):
        if body.get_outer() != mesh.physics_asset:
            continue
        bone = str(body.get_editor_property("bone_name"))
        if bone != "pelvis" and not bone.startswith("spine_"):
            continue
        for shape in body.get_editor_property("agg_geom").get_editor_property("sphyl_elems"):
            center = shape.get_editor_property("center")
            rotation = shape.get_editor_property("rotation")
            axis = rotation.quaternion().rotate_vector(V(0, 0, shape.get_editor_property("length") * .5))
            capsules.append((bone, center - axis, center + axis, shape.get_editor_property("radius")))
    return capsules


def clear_elbow(base, reach, center, radius, bend, direction, ribs):
    # The shoulder socket sits in the deltoid. Test the free upper arm and
    # the forearm against the animated physics bodies, keeping both wrists fixed.
    def cost(angle):
        radians = math.radians(angle)
        normal = bend * math.cos(radians) + direction.cross(bend) * math.sin(radians)
        elbow = center + normal * radius
        upper = base + (elbow - base) * .30
        penetration = 0.
        for start, end, size in ribs:
            for a, b, thickness in ((upper, elbow, 5.75), (elbow, reach, 4.75)):
                near, far = ue.MathLibrary.find_nearest_points_on_line_segments(a, b, start, end)
                penetration = max(penetration, size + thickness + 1.5 - (near - far).length())
        return penetration ** 2 + .0003 * angle ** 2, elbow

    best_cost, best_elbow = cost(0)
    if best_cost:
        for angle in range(5, 111, 5):
            for signed in (angle, -angle):
                score, elbow = cost(signed)
                if score < best_cost:
                    best_cost, best_elbow = score, elbow
            if .0003 * (angle + 5) ** 2 >= best_cost:
                break
    return best_elbow


def solve_chain(p, tracks, index, names, goal, rotation, pole=None, pole_weight=0., ribs=(), clearance=0.):
    # Preserve the captured elbow or knee plane, limb lengths, and end-joint orientation.
    upper, lower, tip = names
    a, b, c = [joint(p, n, WORLD) for n in names]
    base, mid, end = a.translation, b.translation, c.translation
    first, second = (mid - base).length(), (end - mid).length()
    direction = unit(goal - base)
    distance = max(abs(first - second) + .05, min(first + second - .05, (goal - base).length()))
    reach = base + direction * distance
    bend = mid - base
    bend = unit(bend - direction * direction.dot(bend))
    if pole is not None:
        projected = pole - direction * direction.dot(pole)
        if projected.length() > .01:
            bend = unit(bend * (1 - pole_weight) + unit(projected) * pole_weight)
    along = (first * first - second * second + distance * distance) / (2 * distance)
    center = base + direction * along
    radius = math.sqrt(max(0, first * first - along * along))
    if ribs:
        clear = unit(clear_elbow(base, reach, center, radius, bend, direction, ribs) - center)
        bend = unit(bend * (1 - clearance) + clear * clearance)
    elbow = center + bend * radius
    qa = ue.MathLibrary.quat_find_between_vectors(mid - base, elbow - base) * a.rotation
    qb = ue.MathLibrary.quat_find_between_vectors(end - mid, reach - elbow) * b.rotation
    if pole is not None and pole_weight:
        # Fix roll as well as the segment direction. A shortest-arc rotation
        # alone can flip the humerus when the two directions are antiparallel.
        before = (mid - base).cross(end - mid)
        after = (elbow - base).cross(reach - elbow)
        if min(before.length(), after.length()) > .01:
            def oriented(old, new, original):
                source = ue.MathLibrary.make_rot_from_xz(old, before).quaternion()
                target = ue.MathLibrary.make_rot_from_xz(new, after).quaternion()
                return target * source.inversed() * original
            qa = oriented(mid - base, elbow - base, a.rotation)
            qb = oriented(end - mid, reach - elbow, b.rotation)
    parent = a.rotation * joint(p, upper).rotation.inversed()
    for n, q in [(upper, parent.inversed() * qa), (lower, qa.inversed() * qb), (tip, qb.inversed() * rotation)]:
        tf = tracks[n][index]
        tf.rotation = q
        tracks[n][index] = tf
    return reach


def fit_player(base, source_tracks, grip, left_grip, edge, height, name, capsules):
    # These are component-space coordinates in the UEFN mannequin's +Y facing convention.
    # The hit point is on the blade, separated from the grip by the full length of the haft.
    anchor = V(0, 114, height)
    mounted_edge = grip.transform_location(edge)
    tracks = {k: [v.copy() for v in values] for k, values in source_tracks.items()}
    support_pose = pose(base, 1.20)
    feet = {side: joint(support_pose, "foot_" + side, WORLD) for side in ("l", "r")}
    idle = pose(base, FRAMES / FPS)
    feet["l"] = joint(idle, "foot_l", WORLD)
    landing = joint(idle, "foot_r", WORLD)
    residuals = []
    previous = None
    support_offset = (left_grip * grip).translation
    for i in range(FRAMES + 1):
        t = i / FPS
        p = pose(base, t)
        weight = smooth((t - .55) / (CONTACT - .55)) if t <= EXTRACTION else 0.
        right = joint(p, "hand_r", WORLD)
        # Keep the edge fixed as the recorded wrists rotate about it during the wrench.
        achievable = fitted_orientation(p, right.rotation, previous, anchor,
                                        (mounted_edge * -1., support_offset - mounted_edge)) if weight else right.rotation
        corrected = ue.Transform(location=right.translation, rotation=achievable.rotator())
        orientation = blend(right, corrected, weight).rotation
        target = anchor - orientation.rotate_vector(mounted_edge)
        goal = right.translation + (target - right.translation) * weight
        tuck = smooth((t - .85) / .38) * (1 - smooth((t - 3.27) / .55))
        poles = [V(-.22, -.38, -1), V(.22, -.38, -1)]
        pole_weight = .80 * tuck
        if t >= EXTRACTION:
            shoulder_r = joint(p, "upperarm_r", WORLD).translation
            shoulder_l = joint(p, "upperarm_l", WORLD).translation
            chest = (shoulder_r + shoulder_l) * .5
            span = shoulder_r - shoulder_l
            outward = unit(V(span.x, span.y, 0))
            forward = outward.cross(V(0, 0, 1))
        if i == round(EXTRACTION * FPS):
            released = ue.Transform(location=goal, rotation=orientation.rotator())
            delta = goal - shoulder_r
            release_offset = V(delta.dot(outward), delta.dot(forward), delta.z)
        elif t > EXTRACTION:
            pull = smooth((t - EXTRACTION) / .29)
            settle = smooth((t - 3.43) / .57)
            # Lead with the right elbow. The support palm stays farther
            # forward and inboard on the haft, clear of the opposite ribs.
            catch = chest + outward * 23 + forward * 27 + V(0, 0, -5)
            start = shoulder_r + outward * release_offset.x + forward * release_offset.y + V(0, 0, release_offset.z)
            goal = start + (catch - start) * pull
            # Swing around the front of the rib cage on the way to the right
            # flank. A straight interpolation cuts inside it on the low catch.
            goal += (forward * 8 + V(0, 0, 5)) * math.sin(math.pi * pull)
            idle_hand = joint(idle, "hand_r", WORLD)
            goal += (idle_hand.translation - goal) * settle
            support_dir = unit(outward * -.84 + forward * .38 + V(0, 0, -.40))
            swing = ue.MathLibrary.quat_find_between_vectors(
                released.rotation.rotate_vector(support_offset), support_dir)
            carry = ue.Transform(rotation=(swing * released.rotation).rotator())
            orientation = blend(blend(released, carry, pull), idle_hand, settle).rotation
            poles = [poles[0] * (1 - pull) + (outward + forward * .35 + V(0, 0, -.68)) * pull,
                     poles[1] * (1 - pull) + (outward * -.70 + forward + V(0, 0, -.50)) * pull]
            pole_weight += (.98 - pole_weight) * pull * (1 - settle)
        previous = orientation
        clearance = smooth((t - (EXTRACTION - .16)) / .16) * (1 - smooth((t - 3.84) / .16))
        ribs = []
        if clearance:
            for bone, a, b, size in capsules:
                xf = joint(p, bone, WORLD)
                ribs.append((xf.transform_location(a), xf.transform_location(b), size))
        wrist = solve_chain(p, tracks, i, ("upperarm_r", "lowerarm_r", "hand_r"), goal, orientation,
                            poles[0], pole_weight, ribs, clearance)
        solved_right = ue.Transform(location=wrist, rotation=orientation.rotator())
        weapon = grip * solved_right
        left = joint(p, "hand_l", WORLD)
        desired = left_grip * weapon
        left_weight = smooth(t / .18) * (1 - smooth((t - 3.84) / .16))
        fitted = blend(left, desired, left_weight)
        solve_chain(p, tracks, i, ("upperarm_l", "lowerarm_l", "hand_l"), fitted.translation, fitted.rotation,
                    poles[1], pole_weight, ribs, clearance)
        for side, planted in feet.items():
            foot = joint(p, "foot_" + side, WORLD)
            plant = smooth((t - .60) / .32)
            goal = blend(foot, planted, plant)
            if side == "r" and t >= EXTRACTION:
                step = smooth((t - EXTRACTION - .065) / .34)
                goal = blend(planted, landing, step)
                goal.translation += V(0, 0, 5.7 * math.sin(math.pi * step))
            solve_chain(p, tracks, i, ("thigh_" + side, "calf_" + side, "foot_" + side), goal.translation, goal.rotation)
        if CONTACT <= t <= EXTRACTION:
            residuals.append((weapon.transform_location(edge) - anchor).length())
    if max(residuals) > .25:
        raise ValueError(f"{name} misses blade contact by {max(residuals):.2f} cm")
    result = create_clip(name, base.get_editor_property("skeleton"))
    store_keys(result, tracks)
    # A pole flip can hit every authored key and still drag the edge out of
    # the head between keys. Sample the evaluated hierarchy at triple rate.
    last = round(EXTRACTION * FPS * 3)
    for sample in range(math.ceil(CONTACT * FPS * 3), last + 1):
        p = pose(result, sample / (FPS * 3))
        weapon = grip * joint(p, "hand_r", WORLD)
        error = (weapon.transform_location(edge) - anchor).length()
        if error > 1.:
            raise ValueError(f"{name} misses contact by {error:.2f} cm at sample {sample}")
    mark_phases(result)
    assert assets.save_loaded_asset(result, False)
    ue.log("AXE_BAKE_CONTACT %s max_cm=%.2f mean_cm=%.2f" % (
        name, max(residuals), sum(residuals) / len(residuals)))
    return result


def victim_clip():
    first = ue.load_asset(ZOMBIE + "/A_ZombieReactionHit")
    second = ue.load_asset(ZOMBIE + "/A_ZombieReactionHit2")
    names = list(map(str, ue.AnimationLibrary.get_animation_track_names(first)))
    tracks = {n: [] for n in names}
    for i in range(FRAMES + 1):
        t = i / FPS
        pre = pose(first, min(.48, .26 + t * .22))
        if t < CONTACT:
            post, w = pre, 0
        else:
            # Accelerate into recoil, suspend it briefly, then let neck and shoulders yield.
            src = .08 + min(.22, (t - CONTACT) * 1.55) + max(0, t - 1.08) * .15
            post = pose(second, src)
            w = smooth((t - CONTACT) / .09)
        for n in names:
            tracks[n].append(blend(joint(pre, n), joint(post, n), w))
    victim = create_clip("A_AxeExecution_Victim", first.get_editor_property("skeleton"))
    store_keys(victim, tracks)
    # Keep the recorded neck and torso reaction while bracing the victim against the blade.
    # Counter the small pelvis shift at each planted foot using the captured knee planes.
    def crown(p):
        head = joint(p, "head", WORLD).translation
        return head + (joint(p, "headtop_end", WORLD).translation - head) * .72

    standing = pose(victim, .49)
    contact = crown(standing)
    legs = [(side + "upleg", side + "leg", side + "foot") for side in ("left", "right")]
    for i in range(FRAMES + 1):
        t = i / FPS
        weight = smooth((t - .45) / .27) * (1 - smooth((t - EXTRACTION) / .24))
        if weight == 0:
            continue
        p = pose(victim, t)
        shift = (contact - crown(p)) * weight
        for leg in legs:
            ankle = joint(p, leg[2], WORLD)
            solve_chain(p, tracks, i, leg, ankle.translation - shift, ankle.rotation)
        hips = tracks["hips"][i]
        hips.translation = hips.translation + shift
    store_keys(victim, tracks)
    mark_phases(victim)
    assert assets.save_loaded_asset(victim, False)
    # Height selection happens while the victim is still in its stun pose.
    # Store the contact point of the subsequent braced pose in mesh space.
    mesh = ue.load_asset("/Game/Survivor/Zombies/Mesh/SK_Zombie")
    socket = next(s for s in ue.ObjectIterator(ue.SkeletalMeshSocket)
                  if s.get_outer() == mesh and str(s.socket_name) == "AxeFinisherContact")
    braced = joint(pose(victim, 1.6), "Head", WORLD).transform_location(socket.relative_location)
    zombie = ue.load_asset("/Game/Survivor/Zombies/BP_Zombie")
    ue.get_default_object(zombie.generated_class()).set_editor_property("AxeBracedContact", braced)
    assert assets.save_loaded_asset(zombie, False)


def set_performance(montage, sequence):
    slots = list(montage.get_editor_property("slot_anim_tracks"))
    slot = slots[0]
    track = slot.get_editor_property("anim_track")
    segment = track.get_editor_property("anim_segments")[0]
    segment.set_editor_property("anim_reference", sequence)
    for key, value in [("anim_start_time", 0.), ("anim_end_time", 4.),
                       ("anim_play_rate", 1.), ("looping_count", 1)]:
        segment.set_editor_property(key, value)
    track.set_editor_property("anim_segments", [segment])
    slot.set_editor_property("anim_track", track)
    slot.set_editor_property("slot_name", "DefaultSlot")
    montage.set_editor_property("slot_anim_tracks", [slot])
    lib = ue.AnimationLibrary
    cue_class = ue.load_class(None, FOLDER + "/AN_AxeExecutionCue.AN_AxeExecutionCue_C")
    track_name = "Axe execution"
    if track_name in map(str, lib.get_animation_notify_track_names(montage)):
        lib.remove_animation_notify_track(montage, track_name)
    lib.add_animation_notify_track(montage, track_name)
    for when, cue in [(CONTACT, "Impact"), (CONTACT, "Impact blood"), (.80, "Voice"),
                      (1.51, "Resistance"), (EXTRACTION, "Extraction"),
                      (EXTRACTION, "Extraction blood"), (3.20, "Recovery"), (3.59, "Ground")]:
        notify = lib.add_animation_notify_event(montage, track_name, when, cue_class)
        assert notify is not None, cue
        notify.set_editor_property("Cue", cue)
    editor = ue.get_editor_subsystem(ue.AssetEditorSubsystem)
    editor.open_editor_for_assets([montage])
    assert assets.save_loaded_asset(montage, False)


def build(player_only=False):
    swing = ue.load_asset(SOURCE + "/A_Axe_Attack_InPlace_04")
    idle = ue.load_asset(SOURCE + "/A_Axe_Idle")
    cinematic = ue.load_asset(SOURCE + "/A_Axe_CutScene")
    reference = ue.load_asset(FOLDER + "/Survivor_Axe_ChopColumn")
    base = create_clip("A_AxeExecution_SourceBlend", reference.get_editor_property("skeleton"))
    originals = original_tracks(idle, swing, cinematic, reference)
    store_keys(base, originals)
    assert assets.save_loaded_asset(base, False)
    mesh = ue.load_asset("/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin")
    socket = next(s for s in ue.ObjectIterator(ue.SkeletalMeshSocket)
                  if s.get_outer() == mesh and str(s.get_editor_property("socket_name")) == "AxeGrip_R")
    grip = ue.Transform(location=socket.relative_location, rotation=socket.relative_rotation, scale=socket.relative_scale)
    grab = pose(cinematic, 50 / FPS)
    left_grip = joint(grab, "hand_l", WORLD).make_relative(grip * joint(grab, "hand_r", WORLD))
    # The demo prop has a longer haft. Keep its captured wrist orientation but
    # seat the support palm on the wrapped section of the playable axe.
    weapon = grip * joint(grab, "hand_r", WORLD)
    grasp = (joint(grab, "middle_02_l", WORLD).translation +
             joint(grab, "thumb_02_l", WORLD).translation) * .5
    left_grip.translation += V(40, 0, 0) - weapon.inverse_transform_location(grasp)
    axe = ue.load_asset("/Game/Fab/MeleeComboFullSet/Weapons/Axe/Meshes/SM_Axe")
    # The broad cutting lip is the +Y extremum of this mesh. Read the actual
    # LOD0 edge so reimported geometry and the editable hand socket stay paired.
    sections = [ue.ProceduralMeshLibrary.get_section_from_static_mesh(axe, 0, i)
                for i in range(axe.get_num_sections(0))]
    edge = max((v for section in sections for v in section[0]), key=lambda v: v.y)
    capsules = torso_capsules(mesh)
    for suffix, height in [("", 159), ("_Low", 150), ("_Raised", 167), ("_High", 176)]:
        sequence = fit_player(base, originals, grip, left_grip, edge, height, "A_AxeExecution_Player" + suffix, capsules)
        if player_only:
            continue
        path = FOLDER + "/AM_AxeExecution" + suffix
        if not assets.does_asset_exist(path):
            assert assets.duplicate_asset(FOLDER + "/AM_AxeExecution", path)
        set_performance(ue.load_asset(path), sequence)
    if not player_only:
        victim_clip()
    ue.log("AXE_EXECUTION_BAKE_COMPLETE")


build()
