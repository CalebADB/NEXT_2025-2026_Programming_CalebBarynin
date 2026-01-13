#include "RenderManager.h"

namespace ge
{
	void GRenderManagerComp::Begin()
	{
		GManagerComp::Begin();
	}


    void GRenderManagerComp::AddMeshComp(GMeshComp* MeshComp)
    {
        MeshComps.push_back(MeshComp);
    }

    void GRenderManagerComp::RemoveMeshComp(GMeshComp* MeshComp)
    {
        // Iterator for the vector
        auto MeshCompIter = MeshComps.begin();

        // Iterate through the vector
        while (MeshCompIter != MeshComps.end())
        {
            if (*MeshCompIter == MeshComp)
            {
                MeshComps.erase(MeshCompIter);
                return;
            }
            MeshCompIter++;
        }

        debug::Output(debug::EOutputType::Always, "ERROR: PhysicalComp_%s was not in PhysicalComps", MeshComp->GetCharName());
    }

    void GRenderManagerComp::Update(float deltaTime)
    {
        GComp::Update(deltaTime);
    }

    math::MMatrix4x4 GRenderManagerComp::GetViewMatrix() const
    {
        return ViewMatrix;
    }
    math::MMatrix4x4 GRenderManagerComp::GetProjectionMatrix() const
    {
        return ProjectionMatrix;
    }
}
