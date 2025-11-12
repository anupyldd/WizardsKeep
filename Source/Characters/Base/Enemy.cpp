/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/


Memc<Enemy*> enemiesCont;

/******************************************************************************/

Enemy::Enemy() : deathAnimTimer( 0), targetPtr( null), dead( false), stunned( false), burning( false), wet( false), wanderTimer( 2), wanderTimerRef( 2), wanderWalkTime( -1), wanderTurn( -1)
{
   enemiesCont.add(this);
}

Enemy::~Enemy()
{
   
}

void Enemy::Set(int inHealth, float inAttackRange, float inAggroRange, float inAttackWindup, float inAttackCooldown, 
            SpellElems& inResistElems, SpellElems& inProjElems, int inThreshold, float inTurnSpeed)
{
   ctrl.actor.group(ENEMY_AG);
   
   health            = inHealth;
   
   attackRange       = inAttackRange;
   aggroRange        = inAggroRange;
   
   attackWindup      = inAttackWindup;
   attackWindupRef   = inAttackWindup;
   attackCooldown    = inAttackCooldown;
   attackCooldownRef = inAttackCooldown;
   
   resistElems       = inResistElems;
   projElems         = inProjElems;
   
   threshold         = inThreshold;
   turnSpeed         = inTurnSpeed;
}

void Enemy::Roll()
{
   if(targetLocked) return;
   
   if(followerCont.elms() == 0)
   {
      targetPtr = (BaseCharacter*) playerCont[0].ctrl.actor.obj();
      targetLocked = true;
      
      LogConsole(true);
      Log(S+"Target wizard selected"+'\n');
      
      return;
   }
   
   roll = Random(0, 20);
   
   LogConsole(true);
   Log(S+"Enemy"+enemyID+" rolled "+roll+'\n');
   
   if(roll >= threshold)
   {
      targetPtr = (BaseCharacter*) followerCont[Random(0, followerCont.elms()-1)];
      targetLocked = true;
      
      LogConsole(true);
      Log(S+"Target follower selected"+'\n'); 
      
      return ;
   }
   else
   {
      targetPtr = (BaseCharacter*) playerCont[0].ctrl.actor.obj();
      targetLocked = true;
      
      LogConsole(true);
      Log(S+"Target wizard selected"+'\n');
      
      return;
   }
}

void Enemy::UpdateTargetValid()
{
   if(!targetPtr)
   {
      targetLocked = false;
      
      LogConsole(true);
      Log(S+"Target no longer valid"+'\n');
      
      return;
   }
}

void Enemy::RemoveDeadSpells()
{
   REPA(projCont)
   {
      if(!projCont[i].isValid)
      {
         projCont.remove(i, true);
         
         LogConsole(true);
         Log(S + "Removed enemy spell on index " + i + '\n');
      }
   }
}
/*
void Enemy::UpdateFacing()
{
   Vec2 rotateAngle(pos().z - targetPtr.pos().z, targetPtr.pos().x - pos().x);
   angle.x = LerpAngle(angle.x, Angle(-rotateAngle), 0.5);
}
*/
void Enemy::UpdateState()
{
   UpdatePosInFront();
   
   if(health < 0)
   {
      state = DeadStateEnemy;
      return; 
   }
   
   if(!targetPtr)
   {
      state = IdleStateEnemy;
      targetLocked = false;
   }
   else
   {
      if(Dist(targetPtr->pos(), pos()) < attackRange)
      {
         state = AttackingStateEnemy;
      }
      else if(Dist(targetPtr->pos(), pos()) < aggroRange)
      {
         state = FollowingStateEnemy;
         return;
      }
   }
   
   
   switch(state)
   {
      case DeadStateEnemy:
      {
         if(ctrl.actor.is())
         {
            if(pos().y < -100) ctrl.del();
            if(ctrl.actor.collision()) ctrl.actor.collision(false);
            return;
         }
      }
      break;
      
      case IdleStateEnemy:
      {
         targetPtr = (BaseCharacter*) playerCont[0].ctrl.actor.obj();
         targetLocked = true;
      }
      break;
      
      
   }
}

void Enemy::FollowTarget()
{
   if(FollowingStateEnemy)
   {
      MoveTo(targetPtr->pos(), 0);
   }
   else
   {
      Stop();
   }
}

/******************************************************************************/
// status effects

void Enemy::Stun(float inDuration)
{
   stunned = true;
   stunDuration = inDuration;
}

void Enemy::Burn(float inDuration)
{
   if(wet)
   {
      wet = false;
      return;
   }
   burning = true;
   stunDuration = inDuration;
}

void Enemy::Wet(float inDuration)
{
   if(burning)
   {
      burning = false;
      return;
   }
   wet = true;
   wetDuration = inDuration;
}

void Enemy::StatusUpdate()
{
   if(stunned)
   {
      if(stunDuration > 0) stunDuration -= Time.d();
      else stunned = false;
   }
   
   if(burning)
   {
      if(burnDuration > 0) burnDuration -= Time.d();
      else burning = false;
   }
   
   if(wet)
   {
      if(wetDuration > 0) wetDuration -= Time.d();
      else wet = false;
   }
}

void Enemy::UpdatePosInFront()
{
   Vec dir = Vec(0, 0, 1);
   dir.rotateY(-angle.x);
   dir.normalize();
   posInfront = ctrl.center()+dir;
}

/******************************************************************************/
