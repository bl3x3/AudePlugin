#pragma once
#include <stdint.h>
namespace AudeX {

using  PartTreeNodeID = uint32_t;//和装配树节点互转
using  PartFeatureID = uint32_t;

inline int getPartNodeIndex() { return 0; }
inline int getPartFeatureIDIndex() { return 1; }

}
