/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

Orc::Orc() : wandering( false)
{
   
}

Orc::~Orc()
{
   
}

void Orc::create(Object& obj)
{
   super::create(obj);
   speed = 2;
   
   SpellElems resist;
   SpellElems proj(5, 0, 0, 4);
   Set(100, 3, 15, 0.8f, 3, resist, proj, 10, 0.5f);
}

bool Orc::update()
{
   if(dead)
   {
      return false;
   }
   UpdateState();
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
         FollowTarget();
      break;
      
      case AttackingStateEnemy:
         Attack();
      break;
   }
   
   REPA(projCont) projCont[i].Update();
   
   return super::update();
}

void Orc::Attack()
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
   
   attackAnim.set(skel, UID(1950683419, 1322601786, 1557052057, 1443074171)); // TODO fix animation start time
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

void Orc::animate()
{
   skel.clear(); 
   
   skel.animateReplace(attackAnim);
   attackAnim.updateAuto(5, 3, 1.4f);
   
   switch(state)
   {
      case IdleStateEnemy:
      {
         if(wandering) skel.animate(UID(389165223, 1316793709, 119724464, 2359277265), Time.time());
         skel.animate(UID(1056581608, 1177034257, 1931303590, 2449422195), Time.time());
      }
      break;
      
      case FollowingStateEnemy :
      {
         skel.animate(UID(389165223, 1316793709, 119724464, 2359277265), Time.time());
      }
      break;
      
      case AttackingStateEnemy:
      {
         skel.animate(UID(1056581608, 1177034257, 1931303590, 2449422195), Time.time());
      }
      break;
      
      case DeadStateEnemy:
      {
         deathAnimTimer += Time.d();
         skel.animate(UID(2657195277, 1077954754, 1151567026, 3327123468), deathAnimTimer);
      }
      break;
      
   }
   
}

void Orc::CreateProj()
{
   projCont.New().Set(projElems, 0, posInfront, ctrl.center(), targetPtr->ctrl.center(), 1, 0, 0.2f, false, 
                                                UID(408285, 1191529681, 3778730658, 1036502569), ENEMY_AG);
   projCont.last().Launch();
}

void Orc::Wander()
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

void Orc::Die()
{
   SpawnOrcDeath(ctrl.center(), 1, 0.5f);
   dead = true;
}

/******************************************************************************/
