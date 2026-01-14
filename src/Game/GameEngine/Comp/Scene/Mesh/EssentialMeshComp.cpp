#include "EssentialMeshComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"
#include "GameEngine/Actor/World/World.h"


namespace ge
{
    void GEssentialMeshComp::SetEssentialShapeType(EEssentialShapeType Type, math::MVector3 Color)
    {
        this->Type = Type;

        this->Color = Color;
    }
}