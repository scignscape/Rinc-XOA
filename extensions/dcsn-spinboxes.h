
#ifndef DCSN_SPINBOXES__H
#define DCSN_SPINBOXES__H


#include <QSpinBox>
#include <QHBoxLayout>

#include "global-types.h"
#include "accessors.h"

#include "tsl/ordered_map.h"

#include "color_selector.hpp"


class DCSN_Spinboxes
{
 QSpinBox* qsb_d_;
 QSpinBox* qsb_c_;
 QSpinBox* qsb_s_;
 QSpinBox* qsb_n_;

 QHBoxLayout* spinboxes_layout_;

public:

 DCSN_Spinboxes(QWidget* spinboxes_parent = nullptr);

 ACCESSORS(QSpinBox* ,qsb_d)
 ACCESSORS(QSpinBox* ,qsb_c)
 ACCESSORS(QSpinBox* ,qsb_s)
 ACCESSORS(QSpinBox* ,qsb_n)

 ACCESSORS(QHBoxLayout* ,spinboxes_layout)


};

#endif //  DCSN_SPINBOXES__H
