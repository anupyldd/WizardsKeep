/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

Skele::Skele() : wandering( false)
{
   
}

Skele::~Skele()
{
   
}

void Skele::create(Object& obj)
{
   super::create(obj);
   //CreateMoveCtrl();
   //moveCtrl.actor.group(FOLLOWER_AG);
   speed = 5;
   deathAnimTimer = 1;
   
   SpellElems resist;
   SpellElems proj(5, 0, 0, 4);
   Set(100, 3, 15, 0.3f, 2, resist, proj, 10, 0.5f);
}

bool Skele::update()
{
   if(dead)
   {
      return false;
   }
   UpdateState();
   //UpdateTargetValid();
   //Roll();
   RemoveDeadSpells();
   
   switch(state)
   {
      case IdleStateEnemy:
         Wander();      
      break;
      
      case DeadStateEnemy:
         Die();
      break;
      
      case FollowingStateEnemy:
         {
            FollowTarget();
            wandering = false;
         }
      break;
      
      case AttackingStateEnemy:
         {
            wandering = false;
            Attack();
         }
      break;
   }
   
   REPA(projCont) projCont[i].Update();
   
   return super::update();
}

void Skele::Attack()
{
   if(!targetPtr) 
   {
      targetLocked = false;
      return;
   }
   
   UpdateFacing(targetPtr->pos());
   Stop();
   
   if(attackCooldown > 0)
   {
      attackCooldown -= Time.d();
      return;
   }
   
   attackAnim.set(skel, UID(3202635727, 1290576880, 3667305108, 210133052)); // TODO fix animation start time
   LogConsole(true); Log(S+"ENEMY STARTED ATTACKING\n");
      
   if(attackWindup > 0)
   {
      attackWindup -= Time.d();
      return;
   }
   
   attackCooldown = attackCooldownRef;
   attackWindup = attackWindupRef;
   
   CreateProj();
   
   
   
   LogConsole(true); Log(S+"ENEMY ATTACKED\n");
}

void Skele::animate()
{
   skel.clear(); 
   
   skel.animateReplace(attackAnim);
   attackAnim.updateAuto(5, 3, 1.4f);
   
   switch(state)
   {
      case IdleStateEnemy:
      {
         if(wandering) skel.animate(UID(1286298853, 1163553962, 4236021634, 1123127115), Time.time());
         else skel.animate(UID(2893040658, 1190619818, 4107451779, 476080052), Time.time());
      }
      break;
      
      case FollowingStateEnemy :
      {
         skel.animate(UID(1286298853, 1163553962, 4236021634, 1123127115), Time.time());
      }
      break;
      
      case AttackingStateEnemy:
      {
         skel.animate(UID(2893040658, 1190619818, 4107451779, 476080052), Time.time());
      }
      break;
      
      case DeadStateEnemy:
      {
         deathAnimTimer -= Time.d();
         skel.animate(UID(2948792147, 1076693263, 3246806705, 1344883898), deathAnimTimer);
      }
      break;
      
   }
   
}

void Skele::CreateProj()
{
   projCont.New().Set(projElems, 0, posInfront, ctrl.center(), targetPtr->ctrl.center(), 1, 0, 0.2f, false, 
                                                UID(408285, 1191529681, 3778730658, 1036502569), ENEMY_AG);
   projCont.last().Launch();
}

void Skele::Wander()
{
   if(wanderTimer > 0)
   {
      Stop();
      wanderTimer -= Time.d();
      wandering = false;
      return;
   }
   
   wandering = true;
   
   if(wanderWalkTime == -1) wanderWalkTime = Random(1.0f, 3.0f);  
   if(wanderTurn == -1)
   {
      wanderTurn = Random(0, PI);
      newAngle = angle.x + wanderTurn;
   }
   
   angle.x = Lerp(angle.x, newAngle, 0.5f);
   input.move.z = 1;
   
   wanderWalkTime -= Time.d();
   if(wanderWalkTime < 0)
   {
      wanderWalkTime = -1;
      wanderTurn = -1;
      wanderTimer = wanderTimerRef;
   }
}

void Skele::Die()
{
   SpawnSkeleDeath(ctrl.center(), 1, 0.5f);
   dead = true;
}

/******************************************************************************/
