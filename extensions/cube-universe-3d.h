
#ifndef CUBE_UNIVERSE_3D__H
#define CUBE_UNIVERSE_3D__H


#include <QGuiApplication>
#include <QVector3D>
#include <QColor>

#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DExtras/QForwardRenderer>
#include <Qt3DRender/QPointLight>
#include <Qt3DExtras/QTextureMaterial>

#include <Qt3DExtras/QPlaneMesh>
#include <Qt3DRender/QTexture>
#include <Qt3DRender/QPaintedTextureImage>
#include <Qt3DRender/QObjectPicker>

#include <QMouseEvent>

#include <QtMath>

#include "calc/collatz-calculator.h"

#include "global-types.h"

class TransparentTextTexture;

class Cube_Universe_3D : public Qt3DExtras::Qt3DWindow
{
 struct Cube_Entity_Data {
   Qt3DCore::QEntity* cube_entity = nullptr;
   Qt3DExtras::QPhongMaterial* material = nullptr;
   Qt3DCore::QTransform* transform = nullptr;
   Qt3DRender::QObjectPicker* picker = nullptr;

   void cleanup();
 };

 QVector<Cube_Entity_Data> lattice_data_per_cube_;

 Qt3DExtras::QCuboidMesh* cuboid_mesh_ = nullptr;

// struct Lattice_Transients {
//   Qt3DExtras::QCuboidMesh* _cuboid_mesh = nullptr;

//   void cleanup();
// };

// Lattice_Transients current_lattice_transients_;

 Qt3DCore::QEntity* light_entity_ = nullptr;
 Qt3DRender::QPointLight* light_ = nullptr;
 Qt3DCore::QTransform* light_transform_ = nullptr;

 Qt3DCore::QEntity* lattice_root_ = nullptr;

// struct Transients {

//   Qt3DCore::QTransform* lattice_transform = nullptr;

//   void cleanup()
//   {

////    light_transform->deleteLater();
////    light->deleteLater();
////    light_entity->deleteLater();
////    light_entity->setParent(static_cast<Qt3DCore::QNode *>(nullptr));

//    lattice_transform->deleteLater();
////    lattice_root->deleteLater();
//   }
// };


 struct FaceTransform {
  QVector3D pos;
  QQuaternion rot;
 };

 struct Cube_Texture_Face_Data {
   Qt3DCore::QEntity* label_entity = nullptr;
   Qt3DCore::QTransform* label_transform = nullptr;

   Qt3DCore::QEntity* letter_entity = nullptr;
   Qt3DCore::QTransform* letter_transform = nullptr;

   void cleanup()
   {
//    label_entity->deleteLater();
//    label_transform->deleteLater();
//    letter_entity->deleteLater();
//    letter_transform->deleteLater();
   }
 };

 struct Cube_Texture_Data {

//  Qt3DCore::QEntity* cube_entity = nullptr;
  Qt3DRender::QTexture2D* texture = nullptr;
  TransparentTextTexture* texture_image = nullptr;

  Qt3DExtras::QTextureMaterial* material = nullptr;
  Qt3DExtras::QPlaneMesh* plane_mesh = nullptr;

  Qt3DExtras::QPlaneMesh* letter_mesh = nullptr;

  QVector<Cube_Texture_Face_Data> face_data;

  void cleanup();
 };

 QVector<Cube_Texture_Data> data_per_cube_;

//? Transients transients_;

 QStringList badge_letters_;

 Qt3DCore::QEntity* root_entity_ = nullptr;
 Qt3DCore::QTransform* lattice_transform_ = nullptr;

 Qt3DCore::QEntity* lattice_offset_entity_ = nullptr;
 Qt3DCore::QTransform* lattice_offset_transform_ = nullptr;

 QPoint last_pos_;
 bool has_last_pos_ = false;
 bool dragging_ = false;

 QColor default_231_color_ = QColor(255, 255, 255);
 QColor converges_color_ = QColor(245, 185, 66);
 QColor cycles_color_ = QColor(245, 66, 242);
 QColor diverges_color_ = QColor(66, 245, 173);
 QColor indeterminate_color_ = QColor(255, 158, 176);

#if DEBUG_COLOR_CODES
 QVector<int> alt_color_codes_;
#endif

 QVector<u1> color_codes_;
 int color_codes_count_ = 0;

 u2 current_d_ = 0;
 u2 current_c_ = 0;
 u2 current_s_ = 0;
 u2 current_n_ = 0;
 u2 current_r_ = 0;

 u2 reset_count_ = 0;

 QHash<QRgb, QVector<Qt3DExtras::QTextureMaterial*>> letter_materials_cache_;

 QMap<QVector<u2>, u2> sh_map_;

 QMap<QVector<u2>, Cube_Entity_Data> she_map_;

  r4 preset_cube_size_ = 0;
  r4 preset_spacing_ = 0;

 void recalculate_grid_center(u1 x, u1 y, u1 z, u1 shell_size);

 void add_labels_to_cube(Qt3DCore::QEntity* existing_cube_entity,
   const QString &text, float cubeSize = 1.0f,
   const QColor &text_color = Qt::blue, const QColor &outer_badge_color = Qt::white,
   const QColor &inner_badge_color = Qt::black);

 void create_cube_universe_lattice(//Qt3DCore::QEntity* root_entity,
   QVector<int> starts, QVector<u1> color_codes,
 #if DEBUG_COLOR_CODES
   QVector<int> cca,
 #endif
   QVector<QColor> colors,
   u1 gridSize_x = 3, u1 gridSize_y = 3, u1 gridSize_z = 3, float spacing = 2.5f, float cubeSize = 1.0f);

 QVector<Qt3DExtras::QTextureMaterial*> get_letter_materials(
   const QColor& outline_color, const QColor& inner_color,//, const QColor& text_color,
   QStringList* badge_letters = nullptr);

public:

 explicit Cube_Universe_3D();

 void cleanup();

 void reset(u2 d, u2 c, u2 s, u2 n, u2 r);

 void do_setup(u2 d, u2 c, u2 s, u2 n, u2 r);

 void add_color_codes(u2 n, u2 range = 3, u2 d_start = 2, u2 c_start = 3, u2 s_start = 1);

 void add_color_code(u2 n, u2 d, u2 c, u2 s);

 void add_color_code(Collatz_Calculator::Behavior b)
 {
  add_color_code((int) b - 1);
 }

 void add_color_code(int val)
 {
  val &= 3; //  just to be sure

  if(color_codes_count_ % 4) // 1 - 7
    color_codes_.last() |= (val << ((color_codes_count_ % 4) << 1));
  else  //if(color_codes_count_) // 8, 16 ...
    color_codes_.push_back(val);

  ++color_codes_count_;
 }


protected:

 void mousePressEvent(QMouseEvent *event) override
 {
  if (event->button() == Qt::LeftButton)
  {
   last_pos_ = event->pos();
   dragging_ = true;
  }
  Qt3DExtras::Qt3DWindow::mousePressEvent(event);
 }

 void mouseMoveEvent(QMouseEvent *event) override
 {
  if (dragging_ && lattice_transform_)
  {
   const QPoint delta = event->pos() - last_pos_;
   last_pos_ = event->pos();

   const QQuaternion rotY = QQuaternion::fromAxisAndAngle(QVector3D(0.0f, 1.0f, 0.0f), delta.x() * 0.4f);
   const QQuaternion rotX = QQuaternion::fromAxisAndAngle(QVector3D(1.0f, 0.0f, 0.0f), delta.y() * 0.4f);
   lattice_transform_->setRotation(rotY * rotX * lattice_transform_->rotation());
  }

  Qt3DExtras::Qt3DWindow::mouseMoveEvent(event);
 }

 void mouseReleaseEvent(QMouseEvent *event) override
 {
  if (event->button() == Qt::LeftButton)
  {
   dragging_ = false;
  }
  Qt3DExtras::Qt3DWindow::mouseReleaseEvent(event);
 }

 void wheelEvent(QWheelEvent *event) override
 {
  if(lattice_transform_)
  {
   const float delta = event->angleDelta().y() / 120.0f;
   const float factor = qPow(1.1f, delta); // Smooth 10% step per notch
   const float newScale = qBound(0.1f, lattice_transform_->scale() * factor, 10.0f);
   lattice_transform_->setScale(newScale);
  }
  Qt3DExtras::Qt3DWindow::wheelEvent(event);
 }

};




#endif // CUBE_UNIVERSE_3D__H

//static Cube_Universe_3D*
