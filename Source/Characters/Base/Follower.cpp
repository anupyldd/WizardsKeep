/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
Memc<Follower*> followerCont;


/******************************************************************************/


Follower::Follower()
{
   followerCont.add(this);
}

Follower::~Follower()
{
   
}

void Follower::Set(int inHealth, float inAttackRange, float inAggroRange, float inAttackWindup, float inAttackCooldown, 
                   SpellElems& inResistElems, SpellElems& inProjElems)
{
   health            = inHealth;
   
   attackRange       = inAttackRange;
   aggroRange        = inAggroRange;
   
   attackWindup      = inAttackWindup;
   attackWindupRef   = inAttackWindup;
   attackCooldown    = inAttackCooldown;
   attackCooldownRef = inAttackCooldown;
   
   resistElems       = inResistElems;
   projElems         = inProjElems;
   
   ctrl.actor.group(FOLLOWER_AG);
}

void Follower::UpdateState()
{
   if(!EnemyManager::inCombat)
   {
      state = IdleStateFollower;
      targetPtr = null;
      return;
   }
   
   if(targetLocked)
   {
      if(!targetPtr)
      {
         targetLocked = false;
         state = IdleStateFollower;
         return;
      }
      
      if(Dist(targetPtr->pos(), pos()) < attackRange)
      {
         state = AttackingStateFollower;
      }
      else
      {
         state = FollowingStateFollower;
      }
   }
   else
   {
      
      REPA(enemiesCont)
      {
         if(enemiesCont[i])
         {
            targetPtr = enemiesCont[i];
            targetLocked = true;
            state = FollowingStateFollower;
            
            LogConsole(true);
            Log(S+"Follower locked to target"+'\n');
            return;
         }
      }
   }
}

void Follower::FollowPlayer()
{
   UpdateSpeed();
   //UpdateFacing(playerCont[0].pos());
   
   targetPtr = null;
   
   if(Dist(pos(), playerCont[0].pos()) > 5)
   {
      actionMoveTo(playerCont[0].pos());
   }
   else
   {
      actionBreak();
   }
   
   
   
   /*
   if(Dist(pos(), playerCont[0].pos()) < 7)
   {
      actionBreak();
      return;
   }
   
   actionMoveTo(playerCont[0].pos());
   */
}

void Follower::FollowEnemy()
{
   if(!targetPtr) return;
   
   if(!targetPtr) 
   {
      targetLocked = false;
      return;
   }
   
   actionMoveTo(targetPtr->pos());
}

void Follower::UpdateSpeed()
{
   if(!playerCont.elms()) return;
   
   if(EnemyManager::inCombat)
   {
      speed = playerRunSpeed * Time.d();
      return;
   }
   
   speed = playerCont[0].speed; 
}

/******************************************************************************/
