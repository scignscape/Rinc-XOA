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

#include <Qt3DExtras/QPlaneMesh>
#include <Qt3DExtras/QTextureMaterial>
#include <Qt3DRender/QTexture>
#include <Qt3DRender/QPaintedTextureImage>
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


void Cube_Universe_3D::do_setup(u2 d, u2 c, u2 s)
{
 current_d_ = d;
 current_c_ = c;
 current_s_ = s;


 Qt3DCore::QEntity* rootEntity = new Qt3DCore::QEntity();

 // Light source
 Qt3DCore::QEntity* lightEntity = new Qt3DCore::QEntity(rootEntity);
 Qt3DRender::QPointLight* light = new Qt3DRender::QPointLight(lightEntity);
 light->setColor(Qt::white);
 light->setIntensity(1.5f);
 lightEntity->addComponent(light);

 Qt3DCore::QTransform* lightTransform = new Qt3DCore::QTransform(lightEntity);
 lightTransform->setTranslation(QVector3D(15.0f, 20.0f, 15.0f));
 lightEntity->addComponent(lightTransform);

 // Build 3x3x3 cube lattice centered at origin
 Qt3DCore::QEntity* latticeRoot = create_cube_universe_lattice(rootEntity, {d, c, s}, color_codes_,
                                                              #if DEBUG_COLOR_CODES
                                                               alt_color_codes_,
                                                              #endif
                                                               {default_231_color_, converges_color_, cycles_color_, diverges_color_, indeterminate_color_});
 Qt3DCore::QTransform* latticeTransform = new Qt3DCore::QTransform(latticeRoot);
 latticeRoot->addComponent(latticeTransform);

 //Cube_Universe_3D* view(latticeTransform);

 transform_ = latticeTransform;

 defaultFrameGraph()->setClearColor(QColor(QStringLiteral("#1e2229")));

 // Camera setup
 //Qt3DRender::QCamera* camera = view.camera();
 camera()->lens()->setPerspectiveProjection(45.0f, 16.0f / 9.0f, 0.1f, 1000.0f);
 camera()->setPosition(QVector3D(10.0f, 10.0f, 14.0f));
 camera()->setViewCenter(QVector3D(0.0f, 0.0f, 0.0f));

 // // Orbit camera controls
 // Qt3DExtras::QOrbitCameraController* camController = new Qt3DExtras::QOrbitCameraController(rootEntity);
 // camController->setLinearSpeed(50.0f);
 // camController->setLookSpeed(180.0f);
 // camController->setCamera(camera);

 setRootEntity(rootEntity);
 resize(1024, 768);
 show();

 //return app.exec();
}




class TransparentTextTexture : public Qt3DRender::QPaintedTextureImage
{
 QString text_;
 QColor text_color_;
 QColor outline_color_;

 bool outlined_;

public:

 TransparentTextTexture(const QString &text, const QColor &outline_color = Qt::black,
   const QColor &text_color = Qt::white,
   Qt3DCore::QNode *parent = nullptr, bool outlined = false)
  : Qt3DRender::QPaintedTextureImage(parent), text_(text), outline_color_(outline_color),
    text_color_(text_color),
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
   painter->fillPath(path, Qt::white);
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


// Helper to create/cache the 6 letter materials once per text_color
QVector<Qt3DExtras::QTextureMaterial*> getLetterMaterials(
  const QColor& outline_color, const QColor &text_color,
  Qt3DCore::QEntity *sceneRoot, QStringList* badge_letters = nullptr)
{
 static QHash<QRgb, QVector<Qt3DExtras::QTextureMaterial*>> cache;
 if (cache.contains(text_color.rgba()))
   return cache[text_color.rgba()];

 const QStringList letters = {"A", "B", "C", "D", "E", "F"};

 if(badge_letters)
   *badge_letters = letters;

 QVector<Qt3DExtras::QTextureMaterial*> mats;
 mats.reserve(6);

 for (const QString &letter : letters)
 {
  auto *tex = new Qt3DRender::QTexture2D(sceneRoot);
  tex->addTextureImage(new TransparentTextTexture(letter, outline_color, text_color, tex, true));

  auto *mat = new Qt3DExtras::QTextureMaterial(sceneRoot);
  mat->setTexture(tex);
  mat->setAlphaBlendingEnabled(true);
  mats.append(mat);
 }

 cache.insert(text_color.rgba(), mats);
 return mats;
}



void addLabelsToCube(Qt3DCore::QEntity *sceneRootEntity, Qt3DCore::QEntity *existingCubeEntity,
  const QString &text, float cubeSize = 1.0f,
  const QColor &text_color = Qt::white, const QColor &outer_badge_color = Qt::red,
  const QColor &inner_badge_color = Qt::white)
{
 QString label_text = text.arg("");

 // Offset slightly beyond half the cube size to prevent z-fighting
 const float offset = (cubeSize * 0.5f) + 0.002f;

 struct FaceTransform {
  QVector3D pos;
  QQuaternion rot;
 };

 const QList<FaceTransform> faces = {
  { { 0.0f,    0.0f,  offset}, QQuaternion::fromEulerAngles( 90.0f,   0.0f, 0.0f) }, // Front (+Z)
  { { 0.0f,    0.0f, -offset}, QQuaternion::fromEulerAngles(-90.0f, 180.0f, 0.0f) }, // Back (-Z)
  { { offset,  0.0f,    0.0f}, QQuaternion::fromEulerAngles(  0.0f,   0.0f,-90.0f) }, // Right (+X)
  { {-offset,  0.0f,    0.0f}, QQuaternion::fromEulerAngles(  0.0f,   0.0f, 90.0f) }, // Left (-X)
  { { 0.0f,  offset,    0.0f}, QQuaternion::fromEulerAngles(  0.0f,   0.0f,  0.0f) }, // Top (+Y)
  { { 0.0f, -offset,    0.0f}, QQuaternion::fromEulerAngles(180.0f,   0.0f,  0.0f) }  // Bottom (-Y)
 };

 // Create ONE texture/material and share it across all 6 faces of this cube to save memory
 auto *texture = new Qt3DRender::QTexture2D(existingCubeEntity);
 texture->addTextureImage(new TransparentTextTexture(label_text, text_color,
   text_color, texture));

 auto *material = new Qt3DExtras::QTextureMaterial(existingCubeEntity);
 material->setTexture(texture);
 material->setAlphaBlendingEnabled(true);

 auto *planeMesh = new Qt3DExtras::QPlaneMesh(existingCubeEntity);
 planeMesh->setWidth(cubeSize);
 planeMesh->setHeight(cubeSize);

 for (const auto &face : faces)
 {
  auto *labelEntity = new Qt3DCore::QEntity(existingCubeEntity);

  auto *transform = new Qt3DCore::QTransform(labelEntity);
  transform->setTranslation(face.pos);
  transform->setRotation(face.rot);

  labelEntity->addComponent(planeMesh);
  labelEntity->addComponent(transform);
  labelEntity->addComponent(material);
 }

 float badgeSize = cubeSize * 0.8f;
 auto *letterMesh = new Qt3DExtras::QPlaneMesh(existingCubeEntity);
 letterMesh->setWidth(badgeSize);
 letterMesh->setHeight(badgeSize);

 static QStringList badge_letters;
 auto letterMaterials = badge_letters.isEmpty()?
    getLetterMaterials(outer_badge_color, inner_badge_color, sceneRootEntity, &badge_letters)
  : getLetterMaterials(outer_badge_color, inner_badge_color, sceneRootEntity);

 for (int i = 0; i < faces.size(); ++i)
 {
  qDebug() << "Label: " << text.arg(badge_letters[i]);

  const auto &face = faces[i];

  auto *labelEntity = new Qt3DCore::QEntity(existingCubeEntity);
  auto *transform = new Qt3DCore::QTransform(labelEntity);
  transform->setTranslation(face.pos);
  transform->setRotation(face.rot);

  labelEntity->addComponent(planeMesh);
  labelEntity->addComponent(transform);
  labelEntity->addComponent(material);

  // Child 'a'-'f' letter overlay (inherits face.pos and face.rot)
  auto *letterEntity = new Qt3DCore::QEntity(labelEntity);
  auto *letterTransform = new Qt3DCore::QTransform(letterEntity);
  letterTransform->setTranslation(QVector3D(cubeSize * 0.30f, 0.001f, cubeSize * 0.30f));

  //?       letterTransform->setTranslation(QVector3D(0.0f, cubeSize * 0.05f, 0.0f));


  letterEntity->addComponent(letterMesh);
  letterEntity->addComponent(letterTransform);
  letterEntity->addComponent(letterMaterials[i]);
 }

 //    for (int i = 0; i setTranslation(face.pos);
 //        transform->setRotation(face.rot);

 //        labelEntity->addComponent(planeMesh);
 //        labelEntity->addComponent(transform);
 //        labelEntity->addComponent(material);

 //        // Child 'a'-'f' letter overlay (inherits face.pos and face.rot)
 //        auto *letterEntity = new Qt3DCore::QEntity(labelEntity);
 //        auto *letterTransform = new Qt3DCore::QTransform(letterEntity);
 //        // QPlaneMesh normal is +Y: Y = 0.001f prevents z-fighting; X/Z place the letter on the face
 //        letterTransform->setTranslation(QVector3D(cubeSize * 0.30f, 0.001f, cubeSize * 0.30f));

 //        letterEntity->addComponent(letterMesh);
 //        letterEntity->addComponent(letterTransform);
 //        letterEntity->addComponent(letterMaterials[i]);
 //    }

}



static Qt3DCore::QEntity* create_cube_universe_lattice(Qt3DCore::QEntity *rootEntity,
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

 Qt3DCore::QEntity* latticeRoot = new Qt3DCore::QEntity(rootEntity);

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

    QString label = QString("%1, %2, %3\n%4, %5, %6\n(%7%8)")
      .arg(xxs).arg(yys).arg(zzs)
      .arg(x).arg(y).arg(z).arg(count).arg("%1");

    addLabelsToCube(rootEntity, cubeEntity, label, 1.0f, Qt::black);

   }
  }
 }

 return latticeRoot;
}
