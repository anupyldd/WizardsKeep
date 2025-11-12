/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

RangedMinion::RangedMinion()
{
   
}

RangedMinion::~RangedMinion()
{
   
}

void RangedMinion::create(Object& obj)
{
   super::create(obj);
   
   //CreateMoveCtrl();
   //moveCtrl.actor.group(FOLLOWER_AG);
   
   SpellElems resist;
   SpellElems proj(5, 0, 0, 4);
   Set(100, 15, 100, 0.3f, 1.1f, resist, proj, 10, 0.5f);
}

bool RangedMinion::update()
{
   UpdateState();
   UpdateTargetValid();
   Roll();
   RemoveDeadSpells();
   
   switch(state)
   {
      case IdleStateEnemy:
      break;
      
      case FollowingStateEnemy:
         FollowTarget();
      break;
      
      case AttackingStateEnemy:
         Attack();
      break;
   }
   
   return super::update();
}

void RangedMinion::Attack()
{
   if(!targetPtr) 
   {
      targetLocked = false;
      return;
   }
   
   actionBreak();
   
   if(attackCooldown > 0)
   {
      attackCooldown -= Time.d();
      return;
   }
   if(attackWindup > 0)
   {
      attackWindup -= Time.d();
      return;
   }
}

/******************************************************************************/
