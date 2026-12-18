#ifndef HAMSOURCE_H
#define HAMSOURCE_H

#include "HamDataModel.h"
#include <Arduino.h>

// Where a Ham page gets its data. HamWidget draws; a source fetches
// and fills the model.
class HamSource {
public:
    virtual ~HamSource() = default;
    virtual bool fetch(HamDataModel &model) = 0; // true = model filled
    virtual String label() { return ""; } // shown on orb 1 before the first fetch; "" = none
    virtual String name() { return "Ham"; } // WidgetSet's loading screen and log
};

#endif
