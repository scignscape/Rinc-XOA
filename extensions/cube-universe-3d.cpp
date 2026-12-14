#include <QGuiApplication>
#include <QVector3D>
#include <QColor>

#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DExtras/QOrbitCameraController>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DExtras/QForwardRenderer>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QPointLight>

#include <QPainter>
#include <QPainterPath>
#include <QFont>

#include <tuple>

#include <qsortpolicy.h>


#include <QMouseEvent>

#include "cube-universe-3d.h"


Cube_Universe_3D::Cube_Universe_3D()//Qt3DCore::QTransform* targetTransform)
// : transform_(nullptr)
{

}

void Cube_Universe_3D::add_color_codes(u2 n, u2 range, u2 d_start, u2 c_start, u2 s_start)
{
 qDebug() << "\n\nresults -- ";

 for(u2 dd = 0; dd < range; ++dd)
  for(u2 cc = 0; cc < range; ++cc)
   for(u2 ss = 0; ss < range; ++ss)
    add_color_code(n, d_start + dd, c_start + cc, s_start + ss);
 qDebug() << "-- done";
}


void Cube_Universe_3D::add_color_code(u2 n, u2 d, u2 c, u2 s)
{
 static int count = 0;


 Collatz_Calculator::Behavior b = Collatz_Calculator::Behavior::Default_231;
 if(std::tuple{2, 3, 1} == std::make_tuple(d, c, s))
 {
  add_color_code(Collatz_Calculator::Behavior::Indeterminate);
  ++count;
 }
 else
 {
  Collatz_Calculator cc(d, c, s);
  Collatz_Calculator::Analysis_Result r = cc.analyze(n);

  add_color_code(r.behavior);

  //  if(count < 4)
  //    add_color_code(r.behavior);
  //  else if(count == 4)
  //    add_color_code(r.behavior);
  //  else if(count == 5)
  //    add_color_code(r.behavior);

  ++count;

  b = r.behavior;
 }

#if DEBUG_COLOR_CODES
 alt_color_codes_.push_back((int) b);
#endif

 static QStringList behaviors {"231", "Converges", "Cycles", "Diverges", "Indeterminate"};

 qDebug() << "n = %1, d = %2, c = %3, s = %4, r = %5 (%6)"_qt.arg(n).arg(d).arg(c).arg(s)
             .arg((int) b).arg(behaviors.value((int) b));

}

void Cube_Universe_3D::cleanup()
{
 for (Qt3DCore::QNode* node : root_entity_->childNodes())
 {
//  Qt3DCore::QEntity* entity = qobject_cast<Qt3DCore::QEntity*>(node);
//  // Keep non-entities (QRenderSettings, QInputSettings, root QTransform)
//  // AND keep the window's camera!
//  if (entity && entity != camera())
//  {
//   entity->setParent(static_cast<Qt3DCore::QNode*>(nullptr));
//   entity->deleteLater();
//  }
 }
}

void Cube_Universe_3D::reset(u2 d, u2 c, u2 s, u2 n, u2 r)
{
 cleanup();

 for(auto& ctd: data_per_cube_)
   ctd.cleanup();

 data_per_cube_.clear();

// return;

 ++reset_count_;

#if DEBUG_COLOR_CODES
 alt_color_codes_.clear();
#endif

 color_codes_.clear();
 color_codes_count_ = 0;

 letter_materials_cache_.clear();

 do_setup(d, c, s, n, r);
}


#include <Qt3DCore/QEntity>
#include <Qt3DRender/QObjectPicker>


void Cube_Universe_3D::do_setup(u2 d, u2 c, u2 s, u2 n, u2 r)
{
 add_color_codes(n, r, d, c, s);

 current_d_ = d;
 current_c_ = c;
 current_s_ = s;
 current_n_ = n;
 current_r_ = r;

 if(root_entity_)
 {
  // Qt3DCore::QEntity* old_root_entity = root_entity_;

   //?if(old_root_entity)
  //?transients_.cleanup();
 }
 else
 {
  root_entity_ = new Qt3DCore::QEntity();

  light_entity_ = new Qt3DCore::QEntity(root_entity_);
  light_ = new Qt3DRender::QPointLight(light_entity_);

  light_->setColor(Qt::white);
  light_->setIntensity(1.5f);
  light_entity_->addComponent(light_);

  light_transform_ = new Qt3DCore::QTransform(light_entity_);
  light_transform_->setTranslation(QVector3D(15.0f, 20.0f, 15.0f));
  light_entity_->addComponent(light_transform_);


//  // 1. Create the entity and picker
//  auto *entity = new Qt3DCore::QEntity(rootEntity);
//  auto *picker = new Qt3DRender::QObjectPicker(entity);

//// 2. Enable hover tracking (disabled by default)
//  picker->setHoverEnabled(true);

//// 3. Connect to the hover signals
//QObject::connect(picker, &Qt3DRender::QObjectPicker::entered, []() {
//    qDebug() addComponent(picker);

 }

// if(transients_.lattice_root)
// {
//  //?transients_.lattice_root->setParent(static_cast<Qt3DCore::QNode*>(nullptr));
//  //?transients_.lattice_root->deleteLater();
// }


 // Light source

 // Build 3x3x3 cube lattice centered at origin
 //transients_.lattice_root =
 create_cube_universe_lattice({d, c, s}, color_codes_,
   #if DEBUG_COLOR_CODES
   alt_color_codes_,
   #endif
   {default_231_color_, converges_color_, cycles_color_, diverges_color_, indeterminate_color_},
   r, r, r);

 if(!lattice_transform_)
 {
  lattice_transform_ = new Qt3DCore::QTransform(lattice_root_);
  lattice_root_->addComponent(lattice_transform_);
 }
 //Cube_Universe_3D* view(latticeTransform);

 //transform_ = transients_.lattice_transform;

 defaultFrameGraph()->setClearColor(QColor(QStringLiteral("#1e2229")));

 // Camera setup
 //Qt3DRender::QCamera* camera = view.camera();
 camera()->lens()->setPerspectiveProjection(45.0f, 16.0f / 9.0f, 0.1f, 1000.0f);

 camera()->setPosition(QVector3D(6.0f, 6.0f, 5.0f));
 camera()->setViewCenter(QVector3D(0.0f, 0.0f, 0.0f));


//? camera()->setPosition(QVector3D(10.0f, 10.0f, 14.0f));

//? camera()->setViewCenter(QVector3D(0.0f, 0.0f, 0.0f));

 // // Orbit camera controls
 // Qt3DExtras::QOrbitCameraController* camController = new Qt3DExtras::QOrbitCameraController(root_entity);
 // camController->setLinearSpeed(50.0f);
 // camController->setLookSpeed(180.0f);
 // camController->setCamera(camera);

//? setRootEntity(root_entity_);

// if(old_root_entity)
//   delete old_root_entity;
// else
// {

 light_->setIntensity(light_->intensity() == 1.5f ? 1.5001f : 1.5f);

 if(reset_count_ == 0)
 {
  setRootEntity(root_entity_);

  resize(1024, 768);
  show();
 }

 //return app.exec();
}

void Cube_Universe_3D::Cube_Entity_Data::cleanup()
{
 cube_entity->setParent(static_cast<Qt3DCore::QNode *>(nullptr));
 cube_entity->deleteLater();

}


class TransparentTextTexture : public Qt3DRender::QPaintedTextureImage
{
 QString text_;
 QColor text_color_;
 QColor outline_color_;
 QColor inner_color_;

 bool outlined_;

public:

 void refresh() { update(); }

 TransparentTextTexture(const QString &text, const QColor &outline_color,
   const QColor& inner_color, const QColor& text_color,
   Qt3DCore::QNode *parent, bool outlined = false)
  : Qt3DRender::QPaintedTextureImage(parent), text_(text), outline_color_(outline_color),
    inner_color_(inner_color), text_color_(text_color),
    outlined_(outlined)
 {
  setSize(QSize(256, 256));
  update();
 }

 void paint(QPainter *painter) override
 {
  if(outlined_)
  {
   // Outlined badge style: black border + white interior
   QFont font("Arial", 48, QFont::Bold);
   QFontMetrics metrics(font);

   QSize texSize = size();
   QRect textBounds = metrics.boundingRect(text_);
   int x = (texSize.width() - textBounds.width()) / 2 - textBounds.left();
   int y = (texSize.height() + metrics.ascent() - metrics.descent()) / 2;

   QPainterPath path;
   path.addText(x, y, font, text_);

   QPen outlinePen(outline_color_);
   outlinePen.setWidthF(6.0);
   outlinePen.setJoinStyle(Qt::RoundJoin);
   painter->strokePath(path, outlinePen);
   painter->fillPath(path, inner_color_);
  }
  else
  {
   painter->fillRect(0, 0, width(), height(), Qt::transparent);
   painter->setRenderHint(QPainter::Antialiasing);
   painter->setRenderHint(QPainter::TextAntialiasing);
   painter->setPen(text_color_);
   painter->setFont(QFont("Arial", 48, QFont::Bold));
   painter->drawText(QRect(0, 0, width(), height()), Qt::AlignCenter, text_);
  }
 }

};


void Cube_Universe_3D::Cube_Texture_Data::cleanup()
{
 for(auto& fd : face_data)
  fd.cleanup();

// plane_mesh->deleteLater();
// material->deleteLater();
// texture_image->deleteLater();
// texture->deleteLater();
// letter_mesh->deleteLater();
}

// Helper to create/cache the 6 letter materials once per text_color
QVector<Qt3DExtras::QTextureMaterial*> Cube_Universe_3D::get_letter_materials(
  const QColor& outline_color, const QColor& inner_color,//, const QColor& text_color,
  QStringList* badge_letters)
{
// if (letter_materials_cache_.contains(inner_color.rgba()))
//   return letter_materials_cache_[inner_color.rgba()];

 const QStringList letters = {"A", "B", "C", "D", "E", "F"};

 if(badge_letters)
   *badge_letters = letters;


 QVector<Qt3DExtras::QTextureMaterial*> result;
// result.reserve(6);



// QVector<Qt3DExtras::QTextureMaterial*> mats;
// mats.reserve(6);

 for (const QString &letter : letters)
 {
  Qt3DRender::QTexture2D* tex = new Qt3DRender::QTexture2D(root_entity_);
  TransparentTextTexture* ttt = new TransparentTextTexture(letter, outline_color, inner_color, inner_color, tex, true);
  tex->addTextureImage(ttt);

  Qt3DExtras::QTextureMaterial* mat = new Qt3DExtras::QTextureMaterial(root_entity_);
  mat->setTexture(tex);
  mat->setAlphaBlendingEnabled(true);
  result.push_back(mat);
 }

 letter_materials_cache_.insert(inner_color.rgba(), result);


 return result;

// for (const QString &letter : letters)
// {
//  auto *tex = new Qt3DRender::QTexture2D(root_entity_);
////  tex->addTextureImage(new TransparentTextTexture(letter, outline_color, inner_color, inner_color, tex, true));

//  auto *mat = new Qt3DExtras::QTextureMaterial(root_entity_);
//  mat->setTexture(tex);
////  mat->setAlphaBlendingEnabled(true);
//  mats.append(mat);
// }

// letter_materials_cache_.insert(inner_color.rgba(), mats);
// return mats;
}



void Cube_Universe_3D::add_labels_to_cube(Qt3DCore::QEntity* existing_cube_entity,
  const QString& text, float cube_size,
  const QColor& text_color, const QColor& outer_badge_color,
  const QColor& inner_badge_color)
{
 QString label_text = text.arg("");

 // Offset slightly beyond half the cube size to prevent z-fighting
 const float offset = (cube_size * 0.5f) + 0.002f;

 const QList<FaceTransform> faces = {
  { { 0.0f,    0.0f,  offset}, QQuaternion::fromEulerAngles( 90.0f,   0.0f, 0.0f) }, // Front (+Z)
  { { 0.0f,    0.0f, -offset}, QQuaternion::fromEulerAngles(-90.0f, 180.0f, 0.0f) }, // Back (-Z)
  { { offset,  0.0f,    0.0f}, QQuaternion::fromEulerAngles(  0.0f,   0.0f,-90.0f) }, // Right (+X)
  { {-offset,  0.0f,    0.0f}, QQuaternion::fromEulerAngles(  0.0f,   0.0f, 90.0f) }, // Left (-X)
  { { 0.0f,  offset,    0.0f}, QQuaternion::fromEulerAngles(  0.0f,   0.0f,  0.0f) }, // Top (+Y)
  { { 0.0f, -offset,    0.0f}, QQuaternion::fromEulerAngles(180.0f,   0.0f,  0.0f) }  // Bottom (-Y)
 };

 // Create ONE texture/material and share it across all 6 faces of this cube to save memory

 data_per_cube_.push_back({});
 Cube_Texture_Data& ctd = data_per_cube_.last();

 //?ctd.cube_entity = existing_cube_entity;

 ctd.texture = new Qt3DRender::QTexture2D(existing_cube_entity);
 ctd.texture_image = new TransparentTextTexture(label_text, QColor(), QColor(),
   text_color, ctd.texture);

 ctd.texture->addTextureImage(ctd.texture_image);
 QMetaObject::invokeMethod(ctd.texture_image,
                           &TransparentTextTexture::refresh,
                           Qt::QueuedConnection);

 ctd.material = new Qt3DExtras::QTextureMaterial(existing_cube_entity);
 ctd.material->setTexture(ctd.texture);
 ctd.material->setAlphaBlendingEnabled(true);

 ctd.plane_mesh = new Qt3DExtras::QPlaneMesh(existing_cube_entity);
 ctd.plane_mesh->setWidth(cube_size);
 ctd.plane_mesh->setHeight(cube_size);


 float badgeSize = cube_size * 0.8f;
 ctd.letter_mesh = new Qt3DExtras::QPlaneMesh(existing_cube_entity);
 ctd.letter_mesh->setWidth(badgeSize);
 ctd.letter_mesh->setHeight(badgeSize);

 ctd.face_data.resize(faces.size());


 //QStringList badge_letters;
 auto letterMaterials = badge_letters_.isEmpty()?
    get_letter_materials(outer_badge_color, inner_badge_color, &badge_letters_)
  : get_letter_materials(outer_badge_color, inner_badge_color);

 Qt3DRender::QFrameGraphNode *leaf = defaultFrameGraph();
 while (true) {
     Qt3DRender::QFrameGraphNode *nextChild = nullptr;
     for (Qt3DCore::QNode *node : leaf->childNodes()) {
         if (auto *fgNode = qobject_cast<Qt3DRender::QFrameGraphNode *>(node)) {
             nextChild = fgNode;
             break;
         }
     }
     if (!nextChild) {
         break;
     }
     leaf = nextChild;
 }

 Qt3DRender::QSortPolicy* sortPolicy = new Qt3DRender::QSortPolicy(leaf);
 sortPolicy->setSortTypes(QVector<Qt3DRender::QSortPolicy::SortType>
   {Qt3DRender::QSortPolicy::BackToFront});

 for (int i = 0; i < faces.size(); ++i)
 {
  const auto& face = faces[i];
  Cube_Texture_Face_Data& fd = ctd.face_data[i];

  fd.label_entity = new Qt3DCore::QEntity(existing_cube_entity);
  fd.label_transform = new Qt3DCore::QTransform(fd.label_entity);
  fd.label_transform->setTranslation(face.pos);
  fd.label_transform->setRotation(face.rot);

  fd.label_entity->addComponent(ctd.plane_mesh);
  fd.label_entity->addComponent(fd.label_transform);
  fd.label_entity->addComponent(ctd.material);

//#ifdef HIDE

  qDebug() << "Label: " << text.arg(badge_letters_[i]);


  // Child 'a'-'f' letter overlay (inherits face.pos and face.rot)
  fd.letter_entity = new Qt3DCore::QEntity(fd.label_entity);
  fd.letter_transform = new Qt3DCore::QTransform(fd.letter_entity);
  fd.letter_transform->setTranslation(QVector3D(cube_size * 0.30f, 0.001f, cube_size * 0.30f));

  //?       letterTransform->setTranslation(QVector3D(0.0f, cube_size * 0.05f, 0.0f));

//#endif //def HIDE

  fd.letter_entity->addComponent(ctd.letter_mesh);
  fd.letter_entity->addComponent(fd.letter_transform);
  fd.letter_entity->addComponent(letterMaterials[i]);


 }


}

inline u2 shell_index(u1 x, u1 y, u1 z)
{
 const u2 r = std::max({x, y, z});
 const u2 base = r * r * r;

 if (x == r)
 {
  return base + y * (r + 1) + z;
 }
 if (y == r)
 {
  return base + (r + 1) * (r + 1) + x * (r + 1) + z;
 }
 // z == r (with x < r and y < r)
 return base + (r + 1) * (r + 1) + r * (r + 1) + x * r + y;
}

void Cube_Universe_3D::recalculate_grid_center(u1 x, u1 y, u1 z,  u1 shell_size)
{

 // 1. Full grid centering offsets (same ones you used when creating the cubes)
 const float full_x = ((ACTUAL_GRID_SIZE - 1) * preset_spacing_) * 0.5f;
 const float full_y = ((ACTUAL_GRID_SIZE - 1) * preset_spacing_) * 0.5f;
 const float full_z = ((ACTUAL_GRID_SIZE - 1) * preset_spacing_) * 0.5f;

 // 2. Visible block half-spans (where vis_x, vis_y, vis_z are counts from 1..gridSize)
 const float vis_half_x = ((x - 1) * preset_spacing_) * 0.5f;
 const float vis_half_y = ((y - 1) * preset_spacing_) * 0.5f;
 const float vis_half_z = ((z - 1) * preset_spacing_) * 0.5f;

 // 3. Center of the visible block in local offset_entity_ coordinates
 const QVector3D new_center {vis_half_x - full_x, vis_half_y - full_y, vis_half_z - full_z};

 // 4. Negate it to slide that center onto lattice_transform_'s (0, 0, 0) pivot
 lattice_offset_transform_->setTranslation(-new_center);


 return;

 if(shell_size == 0)
   shell_size = std::min({x, y, z});
 else
   --shell_size;


 qDebug() << "shell size: " << shell_size;

 if(shell_size == 2)
 {
//  camera()->setPosition(QVector3D(6.0f, 6.0f, 5.0f));
//  camera()->setViewCenter(QVector3D(0.0f, 0.0f, 0.0f));


  QVector3D newCenter {-2.5, -2.5, -2.5};
  lattice_offset_transform_->setTranslation(-newCenter);

//  camera()->setPosition(QVector3D(3.5f, 3.5f, 2.5f));
//  camera()->setViewCenter(QVector3D(-2.5f, -2.5f, -2.5f));

//  camera()->setPosition(QVector3D(3.5f, 3.5f, 2.5f));
//  camera()->setViewCenter(QVector3D(-2.5f, -2.5f, -2.5f));

 }

 else if(shell_size == 12)
 {
  qDebug() << "Actual default position: " << camera()->position();
  qDebug() << "Actual default viewCenter: " << camera()->viewCenter();

//  camera()->setPosition(QVector3D(0.0f, 0.0f, 0.0f));
//  camera()->setViewCenter(QVector3D(0.0f, 0.0f, -100.0f));
 }

 else
 {
  u2 sh = shell_index(x, y, z);
  Qt3DCore::QEntity* emax = lattice_data_per_cube_[sh].cube_entity;
  Qt3DCore::QEntity* emin = lattice_data_per_cube_[0].cube_entity;

  // 1. Retrieve the QTransform component attached to each corner entity
  auto *minTransform = emin->componentsOfType<Qt3DCore::QTransform>().value(0);
  auto *maxTransform = emax->componentsOfType<Qt3DCore::QTransform>().value(0);

  // 2. Safety check before dereferencing
  if (minTransform && maxTransform)
  {
   // Average the two corner positions to get the exact geometric center
   QVector3D center = (minTransform->translation() + maxTransform->translation()) * 0.5f;

     // 3. Point your QCamera at the new center
     // (Optional: preserve your current camera angle and zoom distance)
   QVector3D offset = camera()->position() - camera()->viewCenter();
   camera()->setViewCenter(center);
   camera()->setPosition(center + offset);
  }
 }
}


void Cube_Universe_3D::create_cube_universe_lattice(// Qt3DCore::QEntity* root_entity,
  QVector<int> starts, QVector<u1> color_codes,
#if DEBUG_COLOR_CODES
  QVector<int> cca,
#endif
  QVector<QColor> colors, u1 gridSize_x, u1 gridSize_y, u1 gridSize_z,
  float spacing, float cube_size)
{
 preset_cube_size_ = cube_size;
 preset_spacing_ = spacing;

 int x_start = starts.value(0, 2);
 int y_start = starts.value(1, 3);
 int z_start = starts.value(2, 1);

 if(!lattice_root_)
 {
  lattice_root_ = new Qt3DCore::QEntity(root_entity_);
  cuboid_mesh_ = new Qt3DExtras::QCuboidMesh(lattice_root_);
  cuboid_mesh_->setXExtent(cube_size);
  cuboid_mesh_->setYExtent(cube_size);
  cuboid_mesh_->setZExtent(cube_size);

  lattice_offset_entity_ = new Qt3DCore::QEntity(lattice_root_);
  lattice_offset_transform_ = new Qt3DCore::QTransform();
  lattice_offset_entity_->addComponent(lattice_offset_transform_);
 }
 // Share one mesh across all cubes for better performance


// current_lattice_transients_.cuboid_mesh = new Qt3DExtras::QCuboidMesh(latticeRoot);
// current_lattice_transients_.cuboid_mesh->setXExtent(cube_size);
// current_lattice_transients_.cuboid_mesh->setYExtent(cube_size);
// current_lattice_transients_.cuboid_mesh->setZExtent(cube_size);

 u1 vis_x = gridSize_x;
 u1 vis_y = gridSize_y;
 u1 vis_z = gridSize_z;

 gridSize_x = ACTUAL_GRID_SIZE;
 gridSize_y = ACTUAL_GRID_SIZE;
 gridSize_z = ACTUAL_GRID_SIZE;



 const float x_offset = ((gridSize_x - 1) * spacing) * 0.5f;
 const float y_offset = ((gridSize_y - 1) * spacing) * 0.5f;
 const float z_offset = ((gridSize_z - 1) * spacing) * 0.5f;

 unsigned int count = 0, mask = 3;

 if(lattice_data_per_cube_.size() < (gridSize_x * gridSize_y * gridSize_z))
   lattice_data_per_cube_.resize(gridSize_x * gridSize_y * gridSize_z);


 for (u1 x = 0; x < gridSize_x; ++x)
 {
  for (u1 y = 0; y < gridSize_y; ++y)
  {
   for (u1 z = 0; z < gridSize_z; ++z)
   {
    //    if(color_codes.size())
    //    {
    //     int t1 = (count % 8) << 1;
    //     int t2 = color_codes.last() & mask;
    //     int t3 = t2 >> t1;
    //     qDebug() << "t3 = " << t3;
    //    }

    bool invisible = (x >= vis_x) || (y >= vis_y) || (z >= vis_z);
    bool visible = !invisible;

    QColor cube_color;

    int xxs = 0;
    int yys = 0;
    int zzs = 0;

    if(visible)
    {
     int color_code = color_codes.isEmpty()? 0 : ( (color_codes.first() & mask) >> ((count % 4) << 1) );
     ++count;

     if(count % 4) // not starting a new int
       mask <<= 2;
     else
     {
      mask = 3;
      if(!color_codes.isEmpty())
        color_codes.takeFirst();
     }

     xxs = x + x_start;
     yys = y + y_start;
     zzs = z + z_start;

     if(xxs != 2)
       ++color_code;
     else if(yys != 3)
       ++color_code;
     else if(zzs != 1)
       ++color_code;
     else
       color_code = 0;

 #if DEBUG_COLOR_CODES
     int cca_color = cca.takeFirst();
     qDebug() << "color code = " << color_code;
     qDebug() << "cca color = " << cca_color;
     if(cca_color != color_code)
       qDebug() << "  -> mismatch";
 #endif

     cube_color = colors.value(color_code, Qt::gray);
    }

    else cube_color = Qt::gray;

//?    current_lattice_transients_.lattice_data_per_cube.push_back({});

//    Qt3DCore::QEntity* cube_entity;

    u2 sh = shell_index(x, y, z);

//    sh_map_[{x, y, z}] = sh;

//    if(!she_map_.contains({x, y, z}))
//      she_map_[{x, y, z}] = Cube_Entity_Data();

    Cube_Entity_Data& ced = lattice_data_per_cube_[sh];

//    Cube_Entity_Data& ced = she_map_[{x, y, z}];

    if(ced.cube_entity)
      ced.material->setDiffuse(cube_color);
    else
    {
     ced.cube_entity = new Qt3DCore::QEntity(lattice_offset_entity_);

     ced.material = new Qt3DExtras::QPhongMaterial(ced.cube_entity);
     ced.material->setDiffuse(cube_color);
     ced.cube_entity->addComponent(ced.material);

     ced.transform = new Qt3DCore::QTransform(ced.cube_entity);
     ced.transform->setTranslation(QVector3D(
                                x * spacing - x_offset,
                                y * spacing - y_offset,
                                z * spacing - z_offset
                                ));
     ced.cube_entity->addComponent(ced.transform);

     ced.picker = new Qt3DRender::QObjectPicker(ced.cube_entity);
     ced.picker->setHoverEnabled(true);
     ced.cube_entity->addComponent(ced.picker);
     ced.cube_entity->addComponent(cuboid_mesh_);

    }

    if(invisible)
      ced.cube_entity->setEnabled(false);
    else
      ced.cube_entity->setEnabled(true);

    if(visible)
    {
     bool visible_labels = true;
     QString label = QString("%1, %2, %3\n%4, %5, %6\n(%7%8)")
       .arg(xxs).arg(yys).arg(zzs)
       .arg(x).arg(y).arg(z).arg(sh).arg("%1");

     if(visible_labels)
       add_labels_to_cube(ced.cube_entity, label, 1.0f);
    }


    //    material->setDiffuse(QColor::fromRgbF(
    //                          static_cast<float>(x) / qMax(1, gridSize - 1),
    //                          static_cast<float>(y) / qMax(1, gridSize - 1),
    //                          static_cast<float>(z) / qMax(1, gridSize - 1)
    //                          ));



//    QObject::connect(ced.picker, &Qt3DRender::QObjectPicker::entered, [label]() {
//      qDebug() << "Current cube: " << label;
//    });


   }
  }
 }

 u1 shell_size = std::min({vis_x, vis_y, vis_z});

 recalculate_grid_center(vis_x, vis_y, vis_z, shell_size);

//? qDebug() << "sh map = " << sh_map_;

// return;

// while(count < lattice_data_per_cube_.size())
// {
//  Cube_Entity_Data& ced = lattice_data_per_cube_[count];
//  ced.cube_entity->setEnabled(false);
//  ++count;
// }

// qDebug() << "count = " << count;

// return latticeRoot;
}
