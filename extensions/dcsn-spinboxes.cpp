
#include "dcsn-spinboxes.h"

#include <QDebug>


void DCSN_Spinboxes::default_change_handler(QObject*)
{
 qDebug() << "A callback should be registered for DCSN_Spinboxes changes";
}


DCSN_Spinboxes::DCSN_Spinboxes(u1 maximum_range, QWidget* spinboxes_parent)
{
 change_handler_ = &default_change_handler;

 qsb_d_ = new QSpinBox(spinboxes_parent);
 qsb_d_->setRange(2, 99);
 qsb_d_->setValue(2);
 qsb_c_ = new QSpinBox(spinboxes_parent);
 qsb_c_->setRange(2, 99);
 qsb_c_->setValue(3);
 qsb_s_ = new QSpinBox(spinboxes_parent);
 qsb_s_->setRange(1, 99);
 qsb_s_->setValue(1);
 qsb_n_ = new QSpinBox(spinboxes_parent);
 qsb_n_->setRange(2, 99);
 qsb_n_->setValue(19);

 if(maximum_range)
 {
  qsb_r_ = new QSpinBox(spinboxes_parent);
  qsb_r_->setRange(1, maximum_range);
  qsb_r_->setValue(qMin(maximum_range, (u1) STARTUP_GRID_SIZE));
 }
 else
   qsb_r_ = nullptr;

 qsb_d_->setFixedWidth(120);
 qsb_c_->setFixedWidth(120);
 qsb_s_->setFixedWidth(120);
 qsb_n_->setFixedWidth(120);

 if(qsb_r_)
   qsb_r_->setFixedWidth(120);

 QObject::connect(qsb_d_, QOverload<const QString&>::of(&QSpinBox::valueChanged),
   [this](const QString& v)
 {
  change_handler_(qsb_d_->parent());
 });

 QObject::connect(qsb_c_, QOverload<const QString&>::of(&QSpinBox::valueChanged),
   [this](const QString& v)
 {
  change_handler_(qsb_c_->parent());
 });

 QObject::connect(qsb_s_, QOverload<const QString&>::of(&QSpinBox::valueChanged),
   [this](const QString& v)
 {
  change_handler_(qsb_s_->parent());
 });

 QObject::connect(qsb_n_, QOverload<const QString&>::of(&QSpinBox::valueChanged),
   [this](const QString& v)
 {
  change_handler_(qsb_n_->parent());
 });

 if(qsb_r_)
   QObject::connect(qsb_r_, QOverload<const QString&>::of(&QSpinBox::valueChanged),
     [this](const QString& v)
   {
    change_handler_(qsb_r_->parent());
   });


 spinboxes_layout_ = new QHBoxLayout;

 spinboxes_layout_->addWidget(qsb_d_, 1);
 spinboxes_layout_->addWidget(qsb_c_, 1);
 spinboxes_layout_->addWidget(qsb_s_, 1);
 spinboxes_layout_->addWidget(qsb_n_, 1);

 if(qsb_r_)
   spinboxes_layout_->addWidget(qsb_r_, 1);

 spinboxes_layout_->setSpacing(10);

}

