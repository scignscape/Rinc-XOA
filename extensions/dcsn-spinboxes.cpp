
#include "dcsn-spinboxes.h"

DCSN_Spinboxes::DCSN_Spinboxes(QWidget* spinboxes_parent)
{
 qsb_n_ = new QSpinBox(spinboxes_parent);
 qsb_n_->setRange(2, 99);
 qsb_n_->setValue(19);
 qsb_d_ = new QSpinBox(spinboxes_parent);
 qsb_d_->setRange(2, 99);
 qsb_d_->setValue(2);
 qsb_c_ = new QSpinBox(spinboxes_parent);
 qsb_c_->setRange(2, 99);
 qsb_c_->setValue(3);
 qsb_s_ = new QSpinBox(spinboxes_parent);
 qsb_s_->setRange(1, 99);
 qsb_s_->setValue(1);

 qsb_n_->setFixedWidth(120);
 qsb_d_->setFixedWidth(120);
 qsb_c_->setFixedWidth(120);
 qsb_s_->setFixedWidth(120);

 spinboxes_layout_ = new QHBoxLayout;

 spinboxes_layout_->addWidget(qsb_n_, 1);
 spinboxes_layout_->addWidget(qsb_d_, 1);
 spinboxes_layout_->addWidget(qsb_c_, 1);
 spinboxes_layout_->addWidget(qsb_s_, 1);
 spinboxes_layout_->setSpacing(10);

}

