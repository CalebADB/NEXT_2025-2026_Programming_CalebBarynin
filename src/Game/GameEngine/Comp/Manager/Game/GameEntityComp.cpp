#include "GameEntityComp.h"

#include "GameEngine/Utilities/UtilitiesGameGlobals.h"

namespace ge
{
	void GGameEntityComp::Begin()
	{
		GComp::Begin();
	}

	void GGameEntityComp::Update(float deltaTime)
	{
		GComp::Update(deltaTime);

		if (!bIsGameEntityDataSet) return;

		HandleGameEntityData();
	}
	void GGameEntityComp::Destroy()
	{
		GComp::Destroy();
	}

	void GGameEntityComp::SetGameEntityData(FGameEntityData GameEntityData)
	{
		this->GameEntityData = GameEntityData;
		bIsGameEntityDataSet = true;
	}
	bool GGameEntityComp::GetShouldBeDead()
	{
		return bShouldBeDead;
	}
	void GGameEntityComp::SetShouldBeDead(bool bShouldBeDead)
	{
		this->bShouldBeDead = bShouldBeDead;
	}
	bool GGameEntityComp::GetIsGameEntityDataSet()
	{
		return bIsGameEntityDataSet;
	}
	int GGameEntityComp::GetReward()
	{
		return GameEntityData.Reward;
	}
	void GGameEntityComp::TakeDamage(float Damage)
	{
		GameEntityData.Health -= Damage;

		if (GameEntityData.Health <= 0.0f)
		{
			bShouldBeDead = true;
		}
	}
	float GGameEntityComp::GetDamage()
	{
		if (bShouldBeDead)
		{
			return 0.0f;
		}

		return GameEntityData.Damage;
	}
	void GGameEntityComp::HandleGameEntityData()
	{

	}
}