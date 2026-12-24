#pragma once

#include "Includes.h"
#include "IL2Cpp.h"
#include "Vector2.h"
#include "Vector3.h"
#include "Quaternion.h"
#include "Rect.h"
#include <cmath>
// il3cpp.h is a *generated SDK for another game* (the old Free Fire template).
// Including it here would drag ~1.3M lines of foreign types into every compile
// and shadow the Shadow Hunter types we hand-declare in Struct/Class.h.
// The file stays in the repo, it is simply not part of this build.
#include <iostream>