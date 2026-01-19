#ifndef _GGAMEENTITYCOMP_H
#define _GGAMEENTITYCOMP_H

#include "GameEngine/Comp/Comp.h"

#include "GameEngine/Comp/Manager/Game/GameData.h"

namespace ge
{
    class GGameEntityComp : public GComp
    {
    private:
        bool bIsGameEntityDataSet = false;

        FGameEntityData GameEntityData;
        bool bShouldBeDead = false;

    public:
        GGameEntityComp(const std::string& Name)
            :
            GComp(Name)
        {
        };

        virtual void Begin();

        virtual void Destroy();

    protected:
        virtual void Update(float deltaTime);

    public:
        void SetGameEntityData(FGameEntityData GameEntityData);
        bool GetShouldBeDead();
        void SetShouldBeDead(bool bShouldBeDead);
        bool GetIsGameEntityDataSet();
        int GetReward();
        void TakeDamage(float Damage);
        float GetDamage();

    private:
        void HandleGameEntityData();

    };
};

#endif //_GGAMEENTITYCOMP_H