/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

Ghost::Ghost()
{
   
}

Ghost::~Ghost()
{
   
}

void Ghost::create(Object& obj)
{
   super::create(obj);
   //CreateMoveCtrl();
   //moveCtrl.actor.group(FOLLOWER_AG);
   speed = 2;
   
   SpellElems resist;
   SpellElems proj(5, 0, 0, 4);
   Set(100, 15, 16, 0.8f, 3, resist, proj, 10, 0.5f);
}

bool Ghost::update()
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
         FollowTarget();
      break;
      
      case AttackingStateEnemy:
         Attack();
      break;
   }
   
   REPA(projCont) projCont[i].Update();
   
   return super::update();
}

void Ghost::Attack()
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
   
   attackAnim.set(skel, UID(241159246, 1177061919, 182556595, 180786636)); // TODO fix animation start time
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

void Ghost::animate()
{
   skel.clear(); 
   
   skel.animateReplace(attackAnim);
   attackAnim.updateAuto(5, 3, 1.4f);
   
   switch(state)
   {
      case IdleStateEnemy:
      {
         skel.animate(UID(1876172832, 1324762621, 1542168450, 2556423628), Time.time());
      }
      break;
      
      case FollowingStateEnemy :
      {
         skel.animate(UID(1876172832, 1324762621, 1542168450, 2556423628), Time.time());
      }
      break;
      
      case AttackingStateEnemy:
      {
         skel.animate(UID(1876172832, 1324762621, 1542168450, 2556423628), Time.time());
      }
      break;
      
      case DeadStateEnemy:
      {
         //deathAnimTimer += Time.d();
         //skel.animate(, deathAnimTimer);
      }
      break;
      
   }
   
}

void Ghost::CreateProj()
{
   projCont.New().Set(projElems, 0, posInfront, ctrl.center(), targetPtr->ctrl.center(), 0.5f, 0, 0.2f, true, 
                                                UID(3975839621, 1225737403, 4255353745, 1589437087), ENEMY_AG);
   projCont.last().SetSpeed(0.3f);
   projCont.last().CreateVisuals(UID(3975839621, 1225737403, 4255353745, 1589437087));
   projCont.last().Launch();
}

void Ghost::Wander()
{
   if(wanderTimer > 0)
   {
      Stop();
      wanderTimer -= Time.d();
      return;
   }
   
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

void Ghost::Die()
{
   SpawnGhostDeath(ctrl.center(), 1, 0.5f);
   dead = true;
}

/******************************************************************************/
