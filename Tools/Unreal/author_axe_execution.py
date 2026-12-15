"""Run via Unreal's Execute Python Script to rebake the four player heights.

The existing montages, cues, victim and gameplay timing stay in place.
Call build(player_only=False) for a full rebuild of the paired assets.
"""

import math

import unreal as ue


AXE = "/Game/Survivor/Weapons/Melee/Axe"
ANIMATION = AXE + "/Animation"
FOLDER = ANIMATION + "/Execution"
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


def pulse(t, start, peak, end):
    """One weight transfer with independent effort and recovery times."""
    return smooth((t - start) / (peak - start)) * (1 - smooth((t - peak) / (end - peak)))


def struggle(t):
    # Two failed pulls, a short counter-rock, then a pause to reset the grip.
    first = pulse(t, 1.09, 1.42, 1.66)
    second = pulse(t, 1.62, 1.92, 2.18)
    rock = pulse(t, 2.06, 2.24, 2.43)
    return first - 1.22 * second + .65 * rock, first + second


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
        # Let the raised pose hang, then accelerate through the last third.
        phase = (t - .18) / (CONTACT - .18)
        source_time = .21 + (.594 - .21) * phase * (.63 + .37 * phase)
        p = pose(swing, source_time)
        return p, p, 0
    if t < 1.20:
        # Arrest the downswing at contact. Blend into the cinematic grasp, without its approach.
        return pose(swing, .594), pose(extraction, 1.40), smooth((t - CONTACT) / (1.20 - CONTACT))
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
        sway, strain = struggle(t)
        # Bring the swing's pelvis forward before contact. The two captured
        # clips otherwise make up the entire stride after the impact.
        drive = pulse(t, .44, CONTACT, 1.20)
        sink = pulse(t, .66, .87, 1.15)
        brace = pulse(t, 2.27, 2.55, EXTRACTION + .04)
        recoil = smooth((t - EXTRACTION) / .27) * (1 - smooth((t - 3.36) / .54))
        catch = pulse(t, 2.91, 3.17, 3.57)
        offset = V(3.3 * sway - 4 * catch, 15 * drive - 3.2 * strain + 2 * brace - 14 * recoil,
                   -3.5 * sink - 1.8 * strain - 5 * brace - 2 * recoil - 5 * catch)
        parent = joint(a, "pelvis", WORLD).rotation * joint(a, "pelvis").rotation.inversed()
        tracks["pelvis"][-1].translation += parent.inversed().rotate_vector(offset)
        # The ribs lead the hands. Counter-rotate the neck so the gaze stays
        # near the contact point while the shoulders alternate.
        twist, effort = struggle(t + .045)
        lean = 4 * effort - 6 * brace + 8 * pulse(t, EXTRACTION, 2.94, 3.24) - 5 * catch
        for bone, share in (("spine_01", .26), ("spine_02", .34), ("spine_03", .40), ("neck_01", -.60)):
            if bone in tracks and (twist or lean):
                basis = joint(a, bone, WORLD).rotation * joint(a, bone).rotation.inversed()
                turn = ue.Rotator(roll=-lean * share, yaw=twist * 9 * share).quaternion()
                key = tracks[bone][-1]
                key.rotation = basis.inversed() * turn * basis * key.rotation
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
        cost = .018 * math.degrees(q.angular_distance(desired))**2
        if previous:
            cost += .075 * math.degrees(q.angular_distance(previous))**2
        for offset, (shoulder, inner, outer) in zip(offsets, limits):
            d = (pivot + q.rotate_vector(offset) - shoulder).length()
            cost += 18 * max(inner - d, d - outer, 0.)**2
        return cost

    best = previous if previous is not None else desired
    score = error(best)
    for step in (18, 8, 3, 1, .35):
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
    support_offset = (left_grip * grip).translation
    tracks = {k: [v.copy() for v in values] for k, values in source_tracks.items()}
    support_pose = pose(base, 1.20)
    idle = pose(base, FRAMES / FPS)
    landing = joint(idle, "foot_r", WORLD)
    feet = {"l": joint(idle, "foot_l", WORLD), "r": joint(support_pose, "foot_r", WORLD)}
    # Spread the captured wrist turn across the approach. Filter the hand in
    # component space before solving both arms so their grips stay together.
    approach = []
    previous = None
    impact_frame = math.ceil(CONTACT * FPS)
    for j in range(impact_frame + 1):
        p = pose(base, j / FPS)
        right = joint(p, "hand_r", WORLD)
        weight = smooth((j / FPS - .55) / (CONTACT - .55))
        if weight:
            q = fitted_orientation(p, right.rotation, previous, anchor,
                                   (mounted_edge * -1., support_offset - mounted_edge))
            previous = blend(right, ue.Transform(rotation=q.rotator()), weight).rotation
            target = anchor - previous.rotate_vector(mounted_edge)
            right.translation += (target - right.translation) * weight
            right.rotation = previous
        else:
            previous = right.rotation
        approach.append(right)
    for _ in range(4):
        approach = [approach[0]] + [blend(b, blend(a, c, .5), .6)
                                    for a, b, c in zip(approach, approach[1:], approach[2:])] + [approach[-1]]
    residuals = []
    for i in range(FRAMES + 1):
        t = i / FPS
        p = pose(base, t)
        right = approach[i] if i <= impact_frame else joint(p, "hand_r", WORLD)
        orientation = right.rotation
        goal = right.translation
        sway, effort = struggle(t)
        wrench = ue.Rotator(yaw=10 * sway, roll=-6 * effort).quaternion()
        # Keep the edge fixed as the recorded wrists rotate about it during the wrench.
        if i > impact_frame and t <= EXTRACTION:
            orientation = fitted_orientation(p, wrench * right.rotation, previous, anchor,
                                             (mounted_edge * -1., support_offset - mounted_edge))
            previous = orientation
            goal = anchor - orientation.rotate_vector(mounted_edge)
        if .55 < t < CONTACT:
            # Keep the blade above the crown until the last frame of the strike.
            arc = (t - .55) / (CONTACT - .55)
            goal += V(0, 0, 14 * math.sin(math.pi * arc) * arc)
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
            pull = smooth((t - EXTRACTION) / .21)
            settle = smooth((t - 3.43) / .57)
            # Lead with the right elbow. The support palm stays farther
            # forward and inboard on the haft, clear of the opposite ribs.
            catch = chest + outward * 23 + forward * 27 + V(0, 0, -5)
            start = shoulder_r + outward * release_offset.x + forward * release_offset.y + V(0, 0, release_offset.z)
            goal = start + (catch - start) * pull
            # Swing around the front of the rib cage on the way to the right
            # flank. A straight interpolation cuts inside it on the low catch.
            goal += (forward * 8 + V(0, 0, 10)) * math.sin(math.pi * pull)
            goal += V(0, 0, 6 * pulse(t, 2.85, 2.99, 3.28) - 4 * pulse(t, 3.04, 3.25, 3.52))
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
            goal = planted
            if side == "r" and t < .58:
                advance = smooth((t - .19) / .39)
                goal = blend(landing, planted, advance)
                goal.translation += V(0, 0, 5 * math.sin(math.pi * advance))
            if side == "r" and t >= EXTRACTION:
                step = smooth((t - EXTRACTION - .065) / .32)
                goal = blend(planted, landing, step)
                # Catch the recoil wide, then take a separate settling step.
                reset = smooth((t - 3.50) / .31)
                goal.translation += V(-4, -13, 0) * (step - reset)
                goal.translation += V(0, 0, 8 * math.sin(math.pi * step) + 4 * math.sin(math.pi * reset))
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
    swing = ue.load_asset(ANIMATION + "/Attack/A_Axe_Attack_InPlace_04")
    idle = ue.load_asset(ANIMATION + "/Idle/A_Axe_Idle")
    cinematic = ue.load_asset(FOLDER + "/A_Axe_CutScene")
    reference = ue.load_asset(ANIMATION + "/Action/Survivor_Axe_ChopColumn")
    base = create_clip("A_AxeExecution_SourceBlend", reference.get_editor_property("skeleton"))
    originals = original_tracks(idle, swing, cinematic, reference)
    store_keys(base, originals)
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
    axe = ue.load_asset(AXE + "/Meshes/SM_Axe")
    # The broad cutting lip is the +Y extremum of this mesh. Read the actual
    # LOD0 edge so reimported geometry and the editable hand socket stay paired.
    sections = [ue.ProceduralMeshLibrary.get_section_from_static_mesh(axe, 0, i)
                for i in range(axe.get_num_sections(0))]
    edge = max((v for section in sections for v in section[0]), key=lambda v: v.y)
    capsules = torso_capsules(mesh)
    performances = {}
    for suffix, height in [("", 159), ("_Low", 150), ("_Raised", 167), ("_High", 176)]:
        sequence = fit_player(base, originals, grip, left_grip, edge, height, "A_AxeExecution_Player" + suffix, capsules)
        performances[suffix] = sequence
    # Never persist a partial set if the fit fails at one of the extremes.
    assert assets.save_loaded_asset(base, False)
    for suffix, sequence in performances.items():
        assert assets.save_loaded_asset(sequence, False)
        if player_only:
            continue
        path = FOLDER + "/AM_AxeExecution" + suffix
        if not assets.does_asset_exist(path):
            assert assets.duplicate_asset(FOLDER + "/AM_AxeExecution", path)
        set_performance(ue.load_asset(path), sequence)
    if not player_only:
        victim_clip()
    ue.log("AXE_EXECUTION_BAKE_COMPLETE")


build(player_only=True)
