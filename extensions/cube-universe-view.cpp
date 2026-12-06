
#include "cube-universe-view.h"


Cube_Universe_View::Cube_Universe_View()
{
 setCentralWidget(new QWidget(this));

 main_layout_ = new QVBoxLayout;

 cu3d_ = new Cube_Universe_3D;

 //cu3d_container_ = new QFrame(this);
 cu3d_container_ = QWidget::createWindowContainer(cu3d_, centralWidget());

 cu3d_container_->setMinimumSize(300, 300);
 cu3d_container_->setFocusPolicy(Qt::StrongFocus);

 main_layout_->addWidget(cu3d_container_);

 bottom_layout_ = spinboxes_.spinboxes_layout();

 main_layout_->addLayout(bottom_layout_);

 centralWidget()->setLayout(main_layout_);

 show();
}

