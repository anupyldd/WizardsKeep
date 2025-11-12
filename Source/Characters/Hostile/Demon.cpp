/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

Demon::Demon() : wandering( false)
{
   
}

Demon::~Demon()
{
   
}

void Demon::create(Object& obj)
{
   super::create(obj);
   //CreateMoveCtrl();
   //moveCtrl.actor.group(FOLLOWER_AG);
   speed = 3;
   
   SpellElems resist;
   SpellElems proj(5, 0, 0, 4);
   Set(100, 4, 15, 0.8f, 3, resist, proj, 10, 0.5f);
}

bool Demon::update()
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
         //Wander();      
      break;
      
      case DeadStateEnemy:
         Die();
      break;
      
      case FollowingStateEnemy:
         FollowTarget();
      break;
      
      case AttackingStateEnemy:
         Attack();
      break;
   }
   
   REPA(projCont) projCont[i].Update();
   
   return super::update();
}

void Demon::Attack()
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
   
   attackAnim.set(skel, UID(619267552, 1233694032, 3629646211, 511568382)); // TODO fix animation start time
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

void Demon::animate()
{
   skel.clear(); 
   
   skel.animateReplace(attackAnim);
   attackAnim.updateAuto(5, 3, 1.4f);
   
   switch(state)
   {
      case IdleStateEnemy:
      {
         if(wandering) skel.animate(UID(2914534406, 1187255351, 2713804422, 88925769), Time.time());
         skel.animate(UID(476788015, 1160760999, 1952097190, 2683343732), Time.time());
      }
      break;
      
      case FollowingStateEnemy :
      {
         skel.animate(UID(2914534406, 1187255351, 2713804422, 88925769), Time.time());
      }
      break;
      
      case AttackingStateEnemy:
      {
         skel.animate(UID(476788015, 1160760999, 1952097190, 2683343732), Time.time());
      }
      break;
      
      case DeadStateEnemy:
      {
         
      }
      break;
      
   }
   
}

void Demon::CreateProj()
{
   projCont.New().Set(projElems, 0, posInfront, ctrl.center(), targetPtr->ctrl.center(), 1, 0, 0.2f, false, 
                                                UID(408285, 1191529681, 3778730658, 1036502569), ENEMY_AG);
   projCont.last().Launch();
}

void Demon::Wander()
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

void Demon::Die()
{
   SpawnDemonDeath(ctrl.center(), 1, 0.5f);
   dead = true;
}


/******************************************************************************/
