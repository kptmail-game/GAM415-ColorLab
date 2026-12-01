"""Preserve the stepping-stone map; assemble every feature in the final gallery."""
import unreal as u
level=u.get_editor_subsystem(u.LevelEditorSubsystem)
a=u.get_editor_subsystem(u.EditorActorSubsystem)
folder='/Game/Week6'
u.EditorAssetLibrary.make_directory(folder)
if u.EditorAssetLibrary.does_asset_exist(folder+'/L_FinalGallery'):
 assert level.load_level(folder+'/L_FinalGallery')
else:
 assert level.new_level_from_template(folder+'/L_FinalGallery','/Game/Week5/L_RelayStation')
cube=u.load_asset('/Engine/BasicShapes/Cube')
def block(name,pos,size,mat):
 o=a.spawn_actor_from_class(u.StaticMeshActor,u.Vector(*pos));o.set_actor_label(name)
 o.static_mesh_component.set_static_mesh(cube);o.static_mesh_component.set_material(0,u.load_asset(mat))
 o.set_actor_scale3d(u.Vector(*(v/100 for v in size)));return o
def label(text,pos,yaw,size=25):
 o=a.spawn_actor_from_class(u.TextRenderActor,u.Vector(*pos),u.Rotator(pitch=0,yaw=yaw,roll=0))
 o.set_actor_label(text);o.text_render.set_text(text);o.text_render.set_world_size(size)
 o.text_render.set_text_render_color(u.Color(230,235,240,255))
# The landmark moves in world space even while the viewer stands still.
# Each is beyond the exit clip plane, so it is visible through the opposite gate.
for name,pos,mat in [('Blue live beacon',(-250,0,180),'/Game/Week5/M_Blue'),('Orange live beacon',(4200,-250,180),'/Game/Week5/M_Orange')]:
 o=a.spawn_actor_from_class(u.load_class(None,'/Script/ColorLab415.LivePortalBeacon'),u.Vector(*pos))
 o.set_actor_label(name);o.get_editor_property('mesh').set_material(0,u.load_asset(mat))
label('LIVE VIEW: WATCH THE ROTATING BEACON',(3900,-800,275),90)
label('LIVE VIEW: WALK SIDEWAYS TO SEE DEPTH',(-500,-430,275),0,22)
# Neutral boards make randomized decal masks and matching paint bursts easy to see.
for y in [-500,0,500]:
 block('Paint impact display',(-1125,y,180),(35,400,300),'/Game/Week5/M_Wall')
label('PAINT RANGE: SHOOT THE PANELS',(-1080,-650,370),0,30)
label('Random projectile color = decal color = paint burst color',(-1080,-650,320),0,18)
level.save_current_level()
u.log('WEEK6_FINAL_ASSETS_COMPLETE')
