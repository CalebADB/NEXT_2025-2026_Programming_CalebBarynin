#include "Manager.h"

namespace ge
{
    void GManagerComp::Update(float deltaTime)
    {
        debug::Output(debug::EOutputType::Update, "Updating GManagerComp_%s ", GetCharName());
    }
    void GManagerComp::Render()
    {
        debug::Output(debug::EOutputType::Render, "Rendering GManagerComp_%s ", GetCharName());
    }

};
