#include "EssentialMeshComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
    void GEssentialMeshComp::SetEssentialShapeType(EEssentialShapeType Type, math::MVector3 Color)
    {
        this->Type = Type;

        this->Color = Color;
    }
}