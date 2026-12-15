

#include <QMainWindow>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include <QLabel>

#include "calc/collatz-calculator.h"

#include "global-types.h"

#include "accessors.h"

#include "cube-universe-3d.h"

#include "dcsn-spinboxes.h"


class Cube_Universe_View : public QMainWindow
{
 Cube_Universe_3D* cu3d_;
 QWidget* cu3d_container_;

 QVBoxLayout* main_layout_;
 QHBoxLayout* bottom_layout_;

 QLabel* info_bar_;

 DCSN_Spinboxes spinboxes_;

 void spinbox_update();

public:

 Cube_Universe_View();

 ACCESSORS(Cube_Universe_3D* ,cu3d)

 void reset_info_bar(QString info)
 {
  info_bar_->setText(info);
 }



};

