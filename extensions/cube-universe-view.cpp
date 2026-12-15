
#include "cube-universe-view.h"


Cube_Universe_View::Cube_Universe_View()
  :  spinboxes_(ACTUAL_GRID_SIZE)
{
 setCentralWidget(new QWidget(this));

 main_layout_ = new QVBoxLayout;

 cu3d_ = new Cube_Universe_3D;
 cu3d_->set_parent_view(this);

 //cu3d_container_ = new QFrame(this);
 cu3d_container_ = QWidget::createWindowContainer(cu3d_, centralWidget());

 cu3d_container_->setMinimumSize(300, 300);
 cu3d_container_->setFocusPolicy(Qt::StrongFocus);

 main_layout_->addWidget(cu3d_container_);

 bottom_layout_ = spinboxes_.spinboxes_layout();

 spinboxes_.set_change_handler([](QObject* parent)
 {
  // //  the centralWidget() is actually the parent
  auto _this = static_cast<Cube_Universe_View*>(parent->parent());
  _this->spinbox_update();
 });

 main_layout_->addLayout(bottom_layout_);

 info_bar_ = new QLabel("loading ...", this);
 main_layout_->addWidget(info_bar_);

 centralWidget()->setLayout(main_layout_);

 show();
}

void Cube_Universe_View::spinbox_update()
{
 u4 d, c, s, n, r;
 spinboxes_.get_values(d, c, s, n, r);
 qDebug() << "d, c, s, n = %1 %2 %3 %4"_qt.arg(d).arg(c).arg(s).arg(n);

 cu3d_->reset(d, c, s, n, r);

//? cu3d_->do_setup(d, c, s, n, r);

 //spinboxes_.reset(2, 3, 1, 19, 3);

 //cu3d_->reset(2, 3, 1, 19, 3);

}


