#include "SceneComp.h"

namespace ge
{
    void GSceneComp::Begin()
    {
        GComp::Begin();

        CalcGlobalTransformData();
    }

    void GSceneComp::UpdateGlobalTransform()
    {
        CalcGlobalTransformData();

        GComp::UpdateGlobalTransform();
    }
    void GSceneComp::Update(float deltaTime)
    {
        GComp::Update(deltaTime);
    }
    void GSceneComp::Render()
    {
        RenderSceneData();
        GComp::Render();
    }
    void GSceneComp::RenderSceneData()
    {
        debug::Output(debug::EOutputType::Render, "ApplySceneData_%s", GetCharName());
    }

    math::MTransformData GSceneComp::GetLocalTransformData() const
    {
        if (!math::MVector3::IsValid(LocalTransformData.Position))
        {
            debug::Output(debug::EOutputType::Always, "Error: LocalTransformData is NaN");
        }

        return LocalTransformData;
    }
    math::MTransformData GSceneComp::GetGlobalTransformData() const
    {
        if (!math::MVector3::IsValid(LocalTransformData.Position))
        {
            debug::Output(debug::EOutputType::Always, "Error: GlobalTransformData is NaN");
        }

        return GlobalTransformData;
    }

    void GSceneComp::SetLocalTransformData(const math::MTransformData LocalTransformData)
    {
        this->LocalTransformData = LocalTransformData;
    }

    void GSceneComp::CalcGlobalTransformData()
    {
        if (Root == nullptr)
        {
            // if root is nullptr then this object is an instance of AActor which already calculates the global transform data
            return;
        }

        GlobalTransformData = Root->GetGlobalTransformData().TransformedBy(LocalTransformData);
    }

};
