/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

MeleeFollower::MeleeFollower()
{
   
}

MeleeFollower::~MeleeFollower()
{
   
}

void MeleeFollower::create(Object& obj)
{
   super::create(obj);
   //CreateMoveCtrl();
   //moveCtrl.actor.group(FOLLOWER_AG);
   
   offsetFromPlayer = 5;
   
   SpellElems resist;
   SpellElems proj(5, 0, 0, 4);              // some random bs
   Set(150, 3, 100, 0.5f, 2, resist, proj);
}

bool MeleeFollower::update()
{
   if(health <= 0)
   {
      //return false;
   }
   
   UpdateState();
   CheckSpeedModMat();
     
   switch(state)
   {
      case IdleStateFollower:
      FollowPlayer();
      break;
      
      case FollowingStateFollower:  // following the enemy
      FollowEnemy();
      break;
      
      case AttackingStateFollower:
      Attack();
      break;
      
      default:
      break;
   }
   
   
   return super::update();
}

void MeleeFollower::Attack()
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
   
   LogConsole(true);
   Log(S + "Follower started attacking" + '\n');
   
   Vec forwardDir = Vec(Sin(-angle.x), 1, Cos(-angle.x));
   Vec posInFront = pos() + forwardDir * Vec(1.1f, 1, 1.1f);
   
   projCont.New();
   projCont.last().SetOwner(this);
   projCont.last().Set(projElems, 0,
                       posInFront, pos(), targetPtr->pos(), 0.3f, 2, 0, true, 
                       UID(797620650, 1074113775, 3188425890, 3611106073), FOLLOWER_AG);
   projCont.last().Launch();
                         
                             
   attackCooldown = attackCooldownRef;
   attackWindup   = attackWindupRef;
                             
                             
   LogConsole(true);
   Log(S + "Follower shot proj" + '\n');
}

/******************************************************************************/
