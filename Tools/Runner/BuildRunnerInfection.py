"""Build Ashen Walker's skinned fungal tissue and matching severed-limb surfaces in Unreal Editor."""
import math
import random
from pathlib import Path

import unreal as u

ZOMBIES = '/Game/Survivor/Zombies'
CREATOR = ZOMBIES + '/MetaHumans'
ROOT = CREATOR + '/RunnerInfection'
SLOT = 'RunnerInfectedTissue'
ed = u.EditorAssetLibrary
assets = u.GeometryScript_AssetUtils
tools = u.AssetToolsHelpers.get_asset_tools()
read_options = u.GeometryScriptCopyMeshFromAssetOptions()
read_lod = u.GeometryScriptMeshReadLOD()
success = u.GeometryScriptOutcomePins.SUCCESS
V = u.Vector
rng = random.Random(712)


def save(asset):
    assert ed.save_loaded_asset(asset, False), asset


def material():
    path = ROOT + '/M_RunnerInfectedTissue'
    m = u.load_asset(path) if ed.does_asset_exist(path) else tools.create_asset('M_RunnerInfectedTissue', ROOT, u.Material, u.MaterialFactoryNew())
    m.set_editor_property('two_sided', True)
    ml = u.MaterialEditingLibrary
    ml.delete_all_material_expressions(m)
    color = ml.create_material_expression(m, u.MaterialExpressionVertexColor, -300, 0)
    assert ml.connect_material_property(color, '', u.MaterialProperty.MP_BASE_COLOR)
    assert ml.connect_material_property(color, 'A', u.MaterialProperty.MP_ROUGHNESS)
    ml.recompile_material(m)
    save(m)
    return m


def read(asset, skeletal=True):
    d = u.DynamicMesh()
    fn = assets.copy_mesh_from_skeletal_mesh if skeletal else assets.copy_mesh_from_static_mesh
    assert fn(asset, d, read_options, read_lod)[1] == success
    return d


def positions(d):
    return d.get_all_vertex_positions(True)[1].convert_vector_list_to_array()


def unit(v):
    return v / max(.0001, math.sqrt(v.x*v.x + v.y*v.y + v.z*v.z))


def cross(a, b):
    return V(a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x)


class Tissue:
    def __init__(self):
        self.vertices, self.colors, self.faces = [], [], []

    def rings(self, origin, axis, rings, width=1, bend=0, sides=12):
        # Vary each radial profile coherently along its stalk, from the rooted tissue to the spore lip.
        axis = unit(axis)
        across = unit(cross(V(0, 1, 0) if abs(axis.y)<.85 else V(0, 0, 1), axis))
        along = cross(axis, across)
        phase = rng.uniform(0, 6.28)
        first = len(self.vertices)
        for row, (height, radius, tint) in enumerate(rings):
            center = origin + axis*height + across*(bend*height*height)
            for i in range(sides):
                a = 2*math.pi*i/sides
                ripple = 1+.14*math.sin(3*a+phase)+.09*math.cos(5*a-phase)
                p = center + across*(width*radius*ripple*math.cos(a)) + along*(radius*ripple*math.sin(a))
                self.vertices.append(p)
                light = .88+.12*math.cos(3*a+phase)+rng.uniform(-.045,.045)
                self.colors.append(u.LinearColor(*(v*light for v in tint[:3]),tint[3]))
                if row:
                    b = first + row*sides+i
                    c = first + row*sides+(i+1)%sides
                    self.faces.extend([u.IntVector(b-sides,b,c),u.IntVector(b-sides,c,c-sides)])

    def mesh(self, slot=0):
        buf = u.GeometryScriptSimpleMeshBuffers(vertices=self.vertices, triangles=self.faces, vertex_colors=self.colors)
        d = u.DynamicMesh()
        d.append_buffers_to_mesh(buf,slot)
        d.set_per_vertex_normals()
        assert d.get_has_vertex_colors()
        return d


BLOOD=(.092,.009,.009,.28)
FLESH=(.25,.058,.039,.43)
DRY=(.22,.10,.046,.75)
LIP=(.47,.22,.078,.64)
PIT=(.079,.028,.013,.78)
BONE=(.61,.46,.26,.58)


def sample(points, p):
    return min(points,key=lambda v:(v.x-p.x)**2+(v.y-p.y)**2+(v.z-p.z)**2)


def chest_wound(points, start, normal):
    # Fit the wound to the front of each character's own reference-pose chest.
    front = 1 if normal[1] > 0 else -1
    x0, _, z0 = start
    surface = [p for p in points if abs(p.x-x0)<14 and abs(p.z-z0)<15 and p.y*front>2]
    tissue = Tissue()
    char = (.038,.009,.014,.83)
    raw = (.26,.024,.029,.39)
    clot = (.064,.005,.009,.49)
    scar = (.20,.088,.065,.76)
    def strip(x, z, dx, dz, width, profiles, phase):
        span = math.hypot(dx,dz)
        steps = 22
        for i in range(steps+1):
            t = i/steps
            taper = max(.015, math.sin(math.pi*t)**.67)
            sway = taper*(.29*math.sin(8*t+phase)+.13*math.sin(19*t+phase))
            for j,(crosswise,lift,tint) in enumerate(profiles):
                offset = sway + width*taper*crosswise*(1+.15*math.sin(17*t+crosswise+phase))
                px, pz = x+dx*t-dz/span*offset, z+dz*t+dx/span*offset
                neighbors = sorted(((p.x-px)**2+(p.z-pz)**2,p.y*front) for p in surface)[:5]
                weights = [1/(d+.04) for d,_ in neighbors]
                depth = sum(w*y for w,(_,y) in zip(weights,neighbors))/sum(weights)
                tissue.vertices.append(V(px,front*(depth+.15+lift*taper),pz))
                light = .86+.14*math.sin(31*t+2*j+phase)
                tissue.colors.append(u.LinearColor(*(v*light for v in tint[:3]),tint[3]))
                if i and j:
                    k = len(tissue.vertices)-1
                    a = k-len(profiles)
                    tissue.faces.extend([u.IntVector(a-1,k-1,k),u.IntVector(a-1,k,a)])
    rim = [(-1,0,scar),(-.81,.04,char),(-.62,.14,raw),(-.36,.08,clot),
           (.12,.06,clot),(.41,.14,raw),(.66,.21,raw),(.83,.1,char),(1,0,scar)]
    strip(x0-2,z0+2.1,6.1,-6.8,1.27,rim,.4)
    strip(x0+.5,z0+.1,4.9,-1.1,.49,rim,1.7)
    strip(x0+.8,z0-1.3,-1.5,-5,.32,rim,2.1)
    strip(x0-.9,z0+1,2.4,-2.4,.27,[(-1,.18,clot),(-.6,.24,BONE),(.4,.29,(.45,.28,.17,.65)),(1,.16,raw)],.4)
    return tissue.mesh()


def trail(points, start, end, normal, count, wound=False):
    """Follow an anatomical line, sampling the skin again beneath each swelling."""
    tissue = Tissue()
    n = unit(V(*normal))
    a, b = V(*start), V(*end)
    lateral = unit(cross(n, unit(b-a)))
    if wound:
        return chest_wound(points, start, normal)
    for i in range(count):
        t = (i+rng.uniform(.07,.85))/count
        root = sample(points,a+(b-a)*t+lateral*rng.uniform(-.85,.85))
        r = rng.uniform(.43,1.22)
        h = r*rng.uniform(.65,1.14)
        dirt = (.15,.084,.052,.88)
        mottled = (.30,.12,.093,.50) if i%3 else (.23,.094,.069,.70)
        pale = (.37,.196,.135,.47) if i%4 else (.29,.20,.126,.78)
        tissue.rings(root-n*.31,n,[(0,r*.84,dirt),(.32,r*1.1,dirt),
                     (.43+h*.20,r,mottled),(.43+h*.69,r*.73,mottled),
                     (.44+h*.93,r*.38,pale),(.45+h,.012,pale)],rng.uniform(.73,1.48),.035)
        if i%3==1:
            tissue.rings(root+lateral*(r*.94)-n*.12,n,
                         [(0,r*.46,dirt),(.23,r*.52,mottled),(.34,r*.39,pale),(.45,.012,dirt)],1.3)
    return tissue.mesh()

def write_lod(asset, d, mats, names, skeletal):
    opt=u.GeometryScriptCopyMeshToAssetOptions()
    opt.replace_materials=True
    opt.new_materials=mats
    opt.new_material_slot_names=names
    fn=assets.copy_mesh_to_skeletal_mesh if skeletal else assets.copy_mesh_to_static_mesh
    assert fn(d,asset,opt,u.GeometryScriptMeshWriteLOD())[1]==success
    save(asset)


def creator_layer(m):
    path=ROOT+'/SK_RunnerGrowths'
    character=u.load_asset(CREATOR+'/MHC_AshenWalker')
    u.get_editor_subsystem(u.AssetEditorSubsystem).open_editor_for_assets([character])
    active={}
    for comp in u.ObjectIterator(u.SkeletalMeshComponent):
        if comp.skeletal_mesh_asset and 'MetaHumanDefaultEditorPipelineActor' in comp.get_path_name():
            if comp.get_name() in ('Body','Face') and '/Engine/Transient' in comp.skeletal_mesh_asset.get_path_name():
                active[comp.get_name()]=read(comp.skeletal_mesh_asset)
    body,face=active['Body'],active['Face']
    shirt=u.load_asset(CREATOR+'/RunnerWardrobe/SK_RunnerShirt')
    reference=read(shirt)
    combined=u.DynamicMesh()
    reference.copy_bones_from_mesh(combined)
    combined.mesh_create_bone_weights()
    clouds={'Body':positions(body),'Face':positions(face),'Shirt':positions(reference)}
    # Dressed back uses the shirt surface. Neck, arms and exposed knees use the live skin.
    rows=[
        ('Face','neck_01',(4.2,-3,155),(5.8,1.7,149),(.85,-.4,.1),5,False),
        ('Face','neck_01',(-4,-4,155),(-5.8,-4,150),(-.6,-.8,.15),3,False),
        ('Shirt','spine_04',(7,-12,147),(1,-14,132),(.08,-1,.15),8,False),
        ('Shirt','spine_03',(-3,-14,135),(-8,-12,120),(-.16,-1,.1),5,False),
        ('Body','upperarm_r',(-18,1,139),(-28,3,124),(-.72,.58,.25),6,False),
        ('Body','lowerarm_l',(32,3,119),(41,11,108),(.72,.55,.25),6,False),
        ('Body','calf_l',(12,7,50),(13,6,47),(.2,1,.1),3,False),
        ('Body','thigh_r',(-12,8,56),(-12,8,52),(-.2,1,.12),3,False),
        ('Body','spine_04',(-4,11,143),(-7,10,145),(-.2,1,.2),0,True)]
    for surface,bone,start,end,n,count,wound in rows:
        growth=trail(clouds[surface],start,end,n,count,wound)
        valid,info=reference.get_bone_info(bone)[1:]
        assert valid,bone
        if surface!='Shirt':
            valid,src=body.get_bone_info(bone)[1:]
            assert valid,bone
            growth.inverse_transform_mesh(src.world_transform)
            growth.transform_mesh(info.world_transform)
        bind_append(combined,growth,info.index)
    if ed.does_asset_exist(path):
        mesh=u.load_asset(path)
        write_lod(mesh,combined,[m],[SLOT],True)
    else:
        opt=u.GeometryScriptCreateNewSkeletalMeshAssetOptions(materials={SLOT:m},use_mesh_bone_proportions=True)
        mesh,outcome=u.GeometryScript_NewAssetUtils.create_new_skeletal_mesh_asset_from_mesh(combined,shirt.skeleton,path,opt)
        assert outcome==success
        save(mesh)
    wi_path=ROOT+'/WI_RunnerGrowths'
    if ed.does_asset_exist(wi_path):
        wi=u.load_asset(wi_path)
    else:
        wi=tools.create_asset('WI_RunnerGrowths',ROOT,u.MetaHumanWardrobeItem,u.MetaHumanWardrobeItemFactory())
        ref=u.EditorOnlyAssetReference()
        ref.import_text('(Asset="'+mesh.get_path_name()+'",AssetIdentifier="'+mesh.get_path_name()+'")')
        wi.set_editor_property('principal_asset',ref)
        wi.set_editor_property('pipeline',u.new_object(u.MetaHumanDefaultSkeletalMeshPipeline,outer=wi))
        wi.thumbnail_name='Runner infected tissue'
        save(wi)
    character=u.load_asset(CREATOR+'/MHC_AshenWalker')
    palette=character.get_editor_property('internal_collection')
    inst=palette.get_editor_property('default_instance')
    character.modify()
    palette.modify()
    keys=palette.get_item_keys_for_wardrobe_item(wi)
    key=keys[0] if keys else palette.try_add_item_from_wardrobe_item('SkeletalMesh',wi)
    if not any('WI_RunnerGrowths' in s.export_text() for s in inst.get_slot_selection_data()):
        inst.modify()
        assert inst.try_add_slot_selection(u.MetaHumanPipelineSlotSelection(slot_name='SkeletalMesh',selected_item=key))
    save(character)
    return character


def bind_append(body, growth, bone_index):
    first=body.get_num_vertex_i_ds()
    body.append_mesh(growth,u.Transform())
    weights=[u.GeometryScriptBoneWeight(bone_index=bone_index,weight=1)]
    for vertex in range(first,body.get_num_vertex_i_ds()):
        assert body.set_vertex_bone_weights(vertex,weights)[1]


def strip_old(asset, skeletal):
    mesh=read(asset,skeletal)
    slots=list(asset.materials if skeletal else asset.static_materials)
    idx=next((i for i,s in enumerate(slots) if str(s.material_slot_name)==SLOT),len(slots))
    if idx<len(slots):
        assert mesh.delete_triangles_by_material_id(idx)[1]>0
        mesh.remove_unused_vertices()
        mesh.compact_mesh()
    return mesh,slots,idx


def gameplay(m):
    zombie=u.load_asset(ZOMBIES+'/Mesh/SK_Zombie')
    body,slots,idx=strip_old(zombie,True)
    points=positions(body)
    rows=[
        ('Neck',None,(4,-5,158),(5,1,152),(.8,-.4,.1),5,False),
        ('Spine2',None,(6,-12,147),(-5,-12,130),(0,-1,.2),9,False),
        ('Spine2',None,(-5,10,143),(-8,11,145),(-.2,1,.2),0,True),
        ('LeftArm','LeftArm',(22,-6,149),(37,-4,146),(.2,-.35,1),6,False),
        ('RightForeArm','RightArm',(-49,1,145),(-64,2,144),(-.2,.6,.7),7,False),
        ('LeftLeg','LeftUpLeg',(12,8,48),(12,6,33),(.3,1,.15),5,False),
        ('RightUpLeg','RightUpLeg',(-12,-8,77),(-12,-8,60),(-.35,-1,.1),6,False)]
    for bone,sever,start,end,n,count,wound in rows:
        valid,info=body.get_bone_info(bone)[1:]
        assert valid,bone
        growth=trail(points,start,end,n,count,wound)
        if sever:
            part=u.load_asset(ZOMBIES+'/Parts/SM_Zombie'+sever)
            local,pslots,pidx=strip_old(part,False)
            fragment=u.DynamicMesh()
            fragment.append_mesh(growth,u.Transform())
            fragment.inverse_transform_mesh(body.get_bone_info(sever)[2].world_transform)
            cap=Tissue()
            r=3.6 if 'Arm' in sever else 5.1
            cap.rings(V(0,-1,0),V(0,1,0),[(0,r*.93,BLOOD),(1.4,r,FLESH),(2.05,r*.81,BLOOD),
                      (1.85,r*.37,FLESH),(2.65,r*.28,BONE),(2.9,r*.19,BONE),(2.6,.02,FLESH)],1.08)
            fragment.append_mesh(cap.mesh(),u.Transform())
            fragment.remap_material_i_ds(0,pidx)
            local.append_mesh(fragment,u.Transform())
            write_slots(part,local,pslots,pidx,m,False)
        growth.remap_material_i_ds(0,idx)
        bind_append(body,growth,info.index)
    write_slots(zombie,body,slots,idx,m,True)


def write_slots(asset,mesh,slots,index,mat,skeletal):
    mats=[s.material_interface for s in slots]
    names=[s.material_slot_name for s in slots]
    if index==len(slots):
        mats.append(mat)
        names.append(SLOT)
    write_lod(asset,mesh,mats,names,skeletal)


def contrast(c):
    sub=u.get_editor_subsystem(u.MetaHumanCharacterEditorSubsystem)
    assert sub.is_object_added_for_editing(c) or sub.try_add_object_to_edit(c)
    skin=c.skin_settings
    overrides=skin.texture_material_overrides
    maps=overrides.texture_overrides
    dest=CREATOR+'/RunnerSkin'
    tex={}
    for name in ['T_RunnerHandsAsh','T_RunnerBrowAsh']:
        task=u.AssetImportTask()
        task.filename=str((Path(u.Paths.project_dir())/'Tools/Runner/Textures'/(name+'.png')).resolve())
        task.destination_path=dest
        task.automated=task.save=task.replace_existing=True
        tools.import_asset_tasks([task])
        tex[name]=u.load_asset(dest+'/'+name)
        assert tex[name]
    body_maps=dict(maps.body)
    face_maps=dict(maps.face)
    body_maps[u.BodyTextureType.BODY_BASECOLOR]=tex['T_RunnerHandsAsh']
    face_maps[u.FaceTextureType.BASECOLOR]=tex['T_RunnerBrowAsh']
    maps.body=body_maps
    maps.face=face_maps
    overrides.texture_overrides=maps
    skin.texture_material_overrides=overrides
    c.modify()
    sub.commit_skin_settings(c,skin)
    eyes=c.eyes_settings
    for side in ['eye_left','eye_right']:
        e=getattr(eyes,side)
        iris=e.iris
        iris.global_tint=u.LinearColor(.57,.044,.034,1)
        iris.limbal_ring_color=u.LinearColor(.012,.003,.004,1)
        e.iris=iris
        sclera=e.sclera
        sclera.tint=u.LinearColor(.34,.082,.066,1)
        sclera.vascularity_intensity=1.15
        e.sclera=sclera
        setattr(eyes,side,e)
    sub.commit_eyes_settings(c,eyes)
    save(c)


def gameplay_contrast():
    # Reconstruct reference-pose coordinates for the bone-local detached meshes.
    # This keeps the pigment fixed to the same knuckles and brow after severing.
    root=ROOT
    zombie=u.load_asset(ZOMBIES+'/Mesh/SK_Zombie')
    reference=read(zombie)
    ml=u.MaterialEditingLibrary
    sources=['Beta_HighLimbsGeoSG3','Beta_Joints_MAT1']
    parents=[]
    expressions="""
float3 p=float3(dot(P,X.rgb)+X.a, dot(P,Y.rgb)+Y.a, dot(P,Z.rgb)+Z.a);
float hand=smoothstep(68.5,76.,abs(p.x));
float eye=length(float2((abs(p.x)-3.55)/3.5,(p.z-170.1)/2.45));
float brow=length(float2((abs(p.x)-3.8)/3.95,(p.z-172.2+.15*abs(abs(p.x)-3.5))/1.0));
float socket=(1.-smoothstep(.48,1.3,min(eye,brow)))*smoothstep(.8,5.2,p.y);
float grit=sin(p.x*4.3+sin(p.z*2.3))*sin(p.y*2.9+p.z*3.1);
float fissure=abs(sin(p.x*.85+p.y*.63+sin(p.z*1.8)+.24*grit));
float3 tissue=lerp(float3(.014,.004,.006),float3(.25,.019,.015),smoothstep(.24,.92,fissure));
return lerp(Base,tissue,saturate(max(hand,socket)*(.88+.1*grit)));
"""
    for src in sources:
        path=root+'/M_Ash_'+src
        mat=u.load_asset(path) if ed.does_asset_exist(path) else ed.duplicate_asset(ZOMBIES+'/Mesh/'+src,path)
        if isinstance(ml.get_material_property_input_node(mat,u.MaterialProperty.MP_BASE_COLOR),u.MaterialExpressionCustom):
            parents.append(mat)
            continue
        original=ml.get_material_property_input_node(mat,u.MaterialProperty.MP_BASE_COLOR)
        pin=ml.get_material_property_input_node_output_name(mat,u.MaterialProperty.MP_BASE_COLOR)
        def expr(cls,x,y):
            return ml.create_material_expression(mat,cls,x,y)
        position=expr(u.MaterialExpressionPreSkinnedPosition,-1000,-400)
        interp=expr(u.MaterialExpressionVertexInterpolator,-780,-400)
        assert ml.connect_material_expressions(position,'',interp,'')
        block=expr(u.MaterialExpressionCustom,-120,-50)
        pins=[]
        for key in ['P','X','Y','Z','Base']:
            inp=u.CustomInput()
            inp.set_editor_property('input_name',key)
            pins.append(inp)
        block.set_editor_property('inputs',pins)
        block.set_editor_property('output_type',u.CustomMaterialOutputType.CMOT_FLOAT3)
        block.set_editor_property('code',expressions)
        assert ml.connect_material_expressions(interp,'',block,'P')
        assert ml.connect_material_expressions(original,pin,block,'Base')
        for j,key in enumerate('XYZ'):
            vector=expr(u.MaterialExpressionVectorParameter,-600,100+150*j)
            vector.set_editor_property('parameter_name','Rest'+key)
            vector.set_editor_property('default_value',u.LinearColor(*(float(i==j) for i in range(3)),0))
            # The vector parameter's RGB output omits A; append A explicitly.
            join=expr(u.MaterialExpressionAppendVector,-350,100+150*j)
            assert ml.connect_material_expressions(vector,'RGB',join,'A')
            assert ml.connect_material_expressions(vector,'A',join,'B')
            assert ml.connect_material_expressions(join,'',block,key)
        assert ml.connect_material_property(block,'',u.MaterialProperty.MP_BASE_COLOR)
        ml.recompile_material(mat)
        save(mat)
        parents.append(mat)
    def assign(asset,bone=None):
        skeletal=isinstance(asset,u.SkeletalMesh)
        slots=list(asset.materials if skeletal else asset.static_materials)
        for slot in slots:
            old=slot.material_interface
            if not old or old.get_name() not in sources:continue
            parent=parents[sources.index(old.get_name())]
            mat=parent
            if bone:
                name='MI_Ash_'+bone+'_'+old.get_name()
                path=root+'/'+name
                if not ed.does_asset_exist(path):
                    mat=tools.create_asset(name,root,u.MaterialInstanceConstant,u.MaterialInstanceConstantFactoryNew())
                    ml.set_material_instance_parent(mat,parent)
                    transform=reference.get_bone_info(bone)[2].world_transform
                    zero=transform.transform_location(V(0,0,0))
                    axes=[transform.transform_location(p)-zero for p in (V(1,0,0),V(0,1,0),V(0,0,1))]
                    for k in 'xyz':
                        ml.set_material_instance_vector_parameter_value(mat,'Rest'+k.upper(),u.LinearColor(*(getattr(a,k) for a in axes),getattr(zero,k)))
                    save(mat)
                else:mat=u.load_asset(path)
            slot.material_interface=mat
        if skeletal:asset.materials=slots
        else:asset.static_materials=slots
        save(asset)
    assign(zombie)
    for bone in ['LeftArm','RightArm','Head']:
        assign(u.load_asset(ZOMBIES+'/Parts/SM_Zombie'+bone),bone)
    for suffix in ['Upper','Lower','Half','Remainder']:
        assign(u.load_asset(ZOMBIES+'/Parts/SM_Head'+suffix),'Head')


def dental_decay(character):
    sub = u.get_editor_subsystem(u.MetaHumanCharacterEditorSubsystem)
    head = character.head_model_settings
    teeth = head.teeth
    teeth.worn_down = .76
    teeth.variation = .69
    teeth.receding_gums = .65
    teeth.tooth_spacing = .19
    teeth.teeth_color = u.LinearColor(.55,.36,.19,1)
    teeth.gum_color = u.LinearColor(.21,.022,.031,1)
    teeth.plaque_amount = .78
    teeth.plaque_color = u.LinearColor(.26,.021,.015,1)
    head.teeth = teeth
    character.modify()
    sub.commit_head_model_settings(character,head)
    save(character)


mat=material()
rng.seed(712)
character=creator_layer(mat)
contrast(character)
dental_decay(character)
rng.seed(819)
gameplay(mat)
gameplay_contrast()
u.log('RUNNER_CYST_REVISION_SAVED')


