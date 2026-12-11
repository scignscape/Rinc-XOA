
#ifndef DCSN_SPINBOXES__H
#define DCSN_SPINBOXES__H


#include <QSpinBox>
#include <QHBoxLayout>

#include "global-types.h"
#include "accessors.h"

#include "tsl/ordered_map.h"

#include "color_selector.hpp"

#include <functional>

class DCSN_Spinboxes
{
 QSpinBox* qsb_d_;
 QSpinBox* qsb_c_;
 QSpinBox* qsb_s_;
 QSpinBox* qsb_n_;
 QSpinBox* qsb_r_;

 QHBoxLayout* spinboxes_layout_;

 void (*change_handler_)(QObject* parent);

 static void default_change_handler(QObject* parent);

public:

 DCSN_Spinboxes(u1 maximum_range = 0, QWidget* spinboxes_parent = nullptr);

 ACCESSORS(QSpinBox* ,qsb_d)
 ACCESSORS(QSpinBox* ,qsb_c)
 ACCESSORS(QSpinBox* ,qsb_s)
 ACCESSORS(QSpinBox* ,qsb_n)
 ACCESSORS(QSpinBox* ,qsb_r)

 ACCESSORS__FNP__VOID(change_handler ,QObject*)

// ACCESSORS__GET_FNP__VOID(change_handler ,QObject*)
// ACCESSORS__SET_FNP__VOID(change_handler ,QObject*)

 ACCESSORS(QHBoxLayout* ,spinboxes_layout)

 void reset(u2 d, u2 c, u2 s, u2 n, u2 r)
 {
  const QSignalBlocker _d(qsb_d_);
  const QSignalBlocker _c(qsb_c_);
  const QSignalBlocker _s(qsb_s_);
  const QSignalBlocker _n(qsb_n_);
  const QSignalBlocker _r(qsb_r_);
  qsb_d_->setValue(d);
  qsb_c_->setValue(c);
  qsb_s_->setValue(s);
  qsb_n_->setValue(n);
  qsb_r_->setValue(r);
 }


 void get_values(u4& d, u4& c, u4& s, u4& n, u4& r)
 {
  d = qsb_d_->text().toInt();
  c = qsb_c_->text().toInt();
  s = qsb_s_->text().toInt();
  n = qsb_n_->text().toInt();
  r = qsb_r_->text().toInt();
 }

 void get_values(u4& d, u4& c, u4& s, u4& n)
 {
  d = qsb_d_->text().toInt();
  c = qsb_c_->text().toInt();
  s = qsb_s_->text().toInt();
  n = qsb_n_->text().toInt();
 }


};

#endif //  DCSN_SPINBOXES__H
