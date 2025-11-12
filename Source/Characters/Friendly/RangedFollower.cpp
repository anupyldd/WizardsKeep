/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

RangedFollower::RangedFollower()
{
   
}

RangedFollower::~RangedFollower()
{
   
}

void RangedFollower::create(Object& obj)
{
   super::create(obj);
   
   
   offsetFromPlayer = -10;
   
   SpellElems resist;
   SpellElems proj(5, 0, 0, 4);              // some random bs
   Set(100, 5, 100, 0.5f, 2, resist, proj);
}

bool RangedFollower::update()
{
   if(health <= 0)
   {
      //return false;
   }
   
   REPA(projCont) projCont[i].Update();
   UpdateState();
   CheckSpeedModMat();
   
     
   switch(state)
   {
      case IdleStateFollower:
         FollowPlayer(); //LogConsole(true); Log(S+"idle state\n");
      break;
      
      case FollowingStateFollower:  // following the enemy
         FollowEnemy(); //LogConsole(true); Log(S+"enemy following state\n");
      break;
      
      case AttackingStateFollower:
         Attack(); //LogConsole(true); Log(S+"attacking state\n");
      break;
      
      default:
      break;
   }
   
   
   return super::update();
}

void RangedFollower::Attack()
{
   if(!targetPtr) 
   {
      targetLocked = false;
      return;
   }
   
   actionBreak();
   UpdateFacing(targetPtr->pos());
   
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
   
   LogConsole(true);
   Log(S + "Follower started attacking" + '\n');
   
   
   forwardDir = Vec(0, 0, 1);
   forwardDir.rotateY(-angle.x);
   forwardDir.normalize();
   posInFront = ctrl.center() + forwardDir;
   
   Vec dir = posInFront - ctrl.center();
   dir.normalize();
   
   projCont.add(AttackProj(projElems, 0, posInFront, posInFront, dir, 0.2f, 0.8f, 1.4f, 
                   true, FOLLOWER_AG));
   projCont.last().Launch();
                             
   attackCooldown = attackCooldownRef;
   attackWindup   = attackWindupRef;
                             
                             
   LogConsole(true);
   Log(S + "Follower shot proj" + '\n');
}

/******************************************************************************/
