
//           Copyright Nathaniel Christen 2026.
//  Distributed under the Boost Software License, Version 1.0.
//     (See accompanying file LICENSE_1_0.txt or copy at
//           http://www.boost.org/LICENSE_1_0.txt)


#ifndef RPL_MODULE__H
#define RPL_MODULE__H

#include <QTextStream>

#include "global-types.h"

#include "accessors.h"

#include "vm-reader.h"
#include "vm-opstatement.h"

#include "../module-base.h"

#include "global-types.h"

#include "otns.h"


#include <QDomDocument>
#include <QDomElement>

OTNS_(ChasmVM)


class RPL_Module : public _Module_Base
{
public:

 RPL_Module(VM_Interpreter* current_interpreter);


};

_OTNS(ChasmVM)

#endif // RPL_MODULE__H
