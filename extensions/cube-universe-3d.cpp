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


#include <QMouseEvent>

#include "cube-universe-3d.h"


Cube_Universe_3D::Cube_Universe_3D()//Qt3DCore::QTransform* targetTransform)
 : transform_(nullptr)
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
  transients_.cleanup();
 }
 else
 {
  root_entity_ = new Qt3DCore::QEntity();
 }

 if(transients_.lattice_root)
 {
  transients_.lattice_root->setParent(static_cast<Qt3DCore::QNode*>(nullptr));
  transients_.lattice_root->deleteLater();
 }


 // Light source
 transients_.light_entity = new Qt3DCore::QEntity(root_entity_);
 transients_.light = new Qt3DRender::QPointLight(transients_.light_entity);

 transients_.light->setColor(Qt::white);
 transients_.light->setIntensity(1.5f);
 transients_.light_entity->addComponent(transients_.light);

 transients_.light_transform = new Qt3DCore::QTransform(transients_.light_entity);
 transients_.light_transform->setTranslation(QVector3D(15.0f, 20.0f, 15.0f));
 transients_.light_entity->addComponent(transients_.light_transform);

 // Build 3x3x3 cube lattice centered at origin
 transients_.lattice_root = create_cube_universe_lattice({d, c, s}, color_codes_,
   #if DEBUG_COLOR_CODES
   alt_color_codes_,
   #endif
   {default_231_color_, converges_color_, cycles_color_, diverges_color_, indeterminate_color_});

 transients_.lattice_transform = new Qt3DCore::QTransform(transients_.lattice_root);
 transients_.lattice_root->addComponent(transients_.lattice_transform);

 //Cube_Universe_3D* view(latticeTransform);

 transform_ = transients_.lattice_transform;

 defaultFrameGraph()->setClearColor(QColor(QStringLiteral("#1e2229")));

 // Camera setup
 //Qt3DRender::QCamera* camera = view.camera();
 camera()->lens()->setPerspectiveProjection(45.0f, 16.0f / 9.0f, 0.1f, 1000.0f);
 camera()->setPosition(QVector3D(10.0f, 10.0f, 14.0f));
 camera()->setViewCenter(QVector3D(0.0f, 0.0f, 0.0f));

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

 if(reset_count_ == 0)
 {
  setRootEntity(root_entity_);

  resize(1024, 768);
  show();
 }

 //return app.exec();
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
 cube_entity->setParent(static_cast<Qt3DCore::QNode *>(nullptr));
 cube_entity->deleteLater();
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
 const float offset = (cube_size * 0.6f) + 0.002f;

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

 ctd.cube_entity = existing_cube_entity;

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


// float badgeSize = cube_size * 0.8f;
// ctd.letter_mesh = new Qt3DExtras::QPlaneMesh(existing_cube_entity);
// ctd.letter_mesh->setWidth(badgeSize);
// ctd.letter_mesh->setHeight(badgeSize);

 ctd.face_data.resize(faces.size());


 //QStringList badge_letters;
 auto letterMaterials = badge_letters_.isEmpty()?
    get_letter_materials(outer_badge_color, inner_badge_color, &badge_letters_)
  : get_letter_materials(outer_badge_color, inner_badge_color);

 for (int i = 0; i < faces.size(); ++i)
 {
  const auto& face = faces[i];
  Cube_Texture_Face_Data& fd = ctd.face_data[i];

//  . Detach old entities immediately before deleteLater() (eliminates the overlap):
//  Wherever you clear the previous scene on spinbox change, you must unparent the old entities synchronously before calling deleteLater() so two sets of cubes never coexist in the scene graph:
  // When clearing old cubes:
//  oldCubeEntity->setParent(static_cast<Qt3DCore::QNode *>(nullptr));
//  oldCubeEntity->deleteLater();

//#include <Qt3DRender/QSortPolicy>
//#include <Qt3DExtras/QForwardRenderer>

// In setup():
//auto *sortPolicy = new Qt3DRender::QSortPolicy(view->defaultFrameGraph());
//sortPolicy->setSortTypes({ Qt3DRender::QSortPolicy::BackToFront });
//Add QSortPolicy with BackToFront to view->defaultFrameGraph() (guarantees transparent labels always draw after opaque cubes):
//In Qt3DExtras::Qt3DWindow, transparent materials (QTextureMaterial with alpha blending) are not guaranteed to render after opaque materials (QPhongMaterial / QDiffuseSpecularMaterial) unless the framegraph includes a back-to-front sort policy. Add this once during your initial setup():

  fd.label_entity = new Qt3DCore::QEntity(existing_cube_entity);
  fd.label_transform = new Qt3DCore::QTransform(fd.label_entity);
  fd.label_transform->setTranslation(face.pos);
  fd.label_transform->setRotation(face.rot);

  fd.label_entity->addComponent(ctd.plane_mesh);
  fd.label_entity->addComponent(fd.label_transform);
  fd.label_entity->addComponent(ctd.material);

#ifdef HIDE

  qDebug() << "Label: " << text.arg(badge_letters_[i]);


  // Child 'a'-'f' letter overlay (inherits face.pos and face.rot)
  fd.letter_entity = new Qt3DCore::QEntity(fd.label_entity);
  fd.letter_transform = new Qt3DCore::QTransform(fd.letter_entity);
  fd.letter_transform->setTranslation(QVector3D(cube_size * 0.30f, 0.001f, cube_size * 0.30f));

  //?       letterTransform->setTranslation(QVector3D(0.0f, cubeSize * 0.05f, 0.0f));

#endif //def HIDE

//  fd.letter_entity->addComponent(ctd.letter_mesh);
//  fd.letter_entity->addComponent(fd.letter_transform);
//  fd.letter_entity->addComponent(letterMaterials[i]);


 }


}


Qt3DCore::QEntity* Cube_Universe_3D::create_cube_universe_lattice(// Qt3DCore::QEntity* root_entity,
  QVector<int> starts, QVector<u1> color_codes,
#if DEBUG_COLOR_CODES
  QVector<int> cca,
#endif
  QVector<QColor> colors, int gridSize_x, int gridSize_y, int gridSize_z,
  float spacing, float cubeSize)
{
 int x_start = starts.value(0, 2);
 int y_start = starts.value(1, 3);
 int z_start = starts.value(2, 1);

 Qt3DCore::QEntity* latticeRoot = new Qt3DCore::QEntity(root_entity_);

 // Share one mesh across all cubes for better performance
 Qt3DExtras::QCuboidMesh* cuboidMesh = new Qt3DExtras::QCuboidMesh(latticeRoot);
 cuboidMesh->setXExtent(cubeSize);
 cuboidMesh->setYExtent(cubeSize);
 cuboidMesh->setZExtent(cubeSize);

 const float x_offset = ((gridSize_x - 1) * spacing) * 0.5f;
 const float y_offset = ((gridSize_y - 1) * spacing) * 0.5f;
 const float z_offset = ((gridSize_z - 1) * spacing) * 0.5f;

 unsigned int count = 0, mask = 3;

 for (int x = 0; x < gridSize_x; ++x)
 {
  for (int y = 0; y < gridSize_y; ++y)
  {
   for (int z = 0; z < gridSize_z; ++z)
   {
    //    if(color_codes.size())
    //    {
    //     int t1 = (count % 8) << 1;
    //     int t2 = color_codes.last() & mask;
    //     int t3 = t2 >> t1;
    //     qDebug() << "t3 = " << t3;
    //    }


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

    int xxs = x + x_start;
    int yys = y + y_start;
    int zzs = z + z_start;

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

    QColor cube_color = colors.value(color_code, Qt::gray);
    //    QColor cube_color = colors.value(cca_color, Qt::white);


    Qt3DCore::QEntity* cubeEntity = new Qt3DCore::QEntity(latticeRoot);
    cubeEntity->addComponent(cuboidMesh);

    Qt3DExtras::QPhongMaterial* material = new Qt3DExtras::QPhongMaterial(cubeEntity);
    material->setDiffuse(cube_color);
    //    material->setDiffuse(QColor::fromRgbF(
    //                          static_cast<float>(x) / qMax(1, gridSize - 1),
    //                          static_cast<float>(y) / qMax(1, gridSize - 1),
    //                          static_cast<float>(z) / qMax(1, gridSize - 1)
    //                          ));
    cubeEntity->addComponent(material);

    auto *transform = new Qt3DCore::QTransform(cubeEntity);
    transform->setTranslation(QVector3D(
                               x * spacing - x_offset,
                               y * spacing - y_offset,
                               z * spacing - z_offset
                               ));
    cubeEntity->addComponent(transform);

 // //

    //if(reset_count_ == 0)
    if(reset_count_ < 20)
    {
     QString label = QString("%1, %2, %3\n%4, %5, %6\n(%7%8)")
       .arg(xxs).arg(yys).arg(zzs)
       .arg(x).arg(y).arg(z).arg(count).arg("%1");

     add_labels_to_cube(cubeEntity, label, 1.0f);
    }

   }
  }
 }

 return latticeRoot;
}
