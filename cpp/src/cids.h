#pragma once

// cids.h — single include that exposes both class UIDs via their class definitions.
//
// WHEN CREATING A NEW PROJECT FROM THIS TEMPLATE:
//   1. Generate two new GUIDs (e.g. https://www.guidgen.com or Visual Studio Tools > Create GUID)
//   2. Replace the four hex values in Processor::cid and Controller::cid in
//      processor.cpp and controller.cpp respectively.
//   3. Never reuse GUIDs across plugins — hosts index plugins by these IDs.

#include "processor.h"
#include "controller.h"
