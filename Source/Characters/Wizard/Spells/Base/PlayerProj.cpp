/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
// Hit detection callback
/******************************************************************************/

/******************************************************************************/
// Base projectile
/******************************************************************************/


PlayerProj::PlayerProj() : speed( 1), isValid( true)
{
   /*
   spellID1 = Random(0, 10000);
   while(SpellManager::spellIDs.find(spellID1) != -1)
   {
      spellID1 = Random(0, 10000);
   }
   SpellManager::spellIDs.add(spellID1);
   
   spellID2 = Random(0, 10000);
   while(SpellManager::spellIDs.find(spellID2) != -1)
   {
      spellID2 = Random(0, 10000);
   }
   SpellManager::spellIDs.add(spellID2); */
}

PlayerProj::PlayerProj(const SpellElems& inElems, float inOffset,
           Vec& inSpawnPos, Vec& inOwnerPos, Vec& inTargetPos, 
           float inProjRad, float inAreaRad, float inLifeTime,
           bool inRangeAttack, CUSTOM_AG inOwnerGroup)
   :
   elems(inElems),
   spawnPos(inSpawnPos),
   ownerPos(inOwnerPos),
   targetPos(inTargetPos),
   projRad(inProjRad),
   areaRad(inAreaRad),
   lifeTime(inLifeTime),
   rangeAttack(inRangeAttack),
   offset(inOffset), speed( 1), isValid( true)
{
   
   
   ownerGroup = inOwnerGroup;
   
   projActor.group(PROJ_AG);
}

PlayerProj::~PlayerProj()
{
   //delete prt;
}

void PlayerProj::Set(const SpellElems& inElems, float inOffset,
            Vec& inSpawnPos, Vec& inOwnerPos, Vec& inTargetPos, 
            float inProjRad, float inAreaRad, float inLifeTime,
            bool inRangeAttack, UID& inVisualsUID, CUSTOM_AG inOwnerGroup)
{
   elems = inElems;
   
   spawnPos  = inSpawnPos;
   ownerPos  = inOwnerPos;
   targetPos = inTargetPos;
   
   offset      = inOffset;
   projRad     = inProjRad;
   areaRad     = inAreaRad;
   lifeTime    = inLifeTime;
   lifeTimeRef = inLifeTime;
   
   rangeAttack = inRangeAttack;
   
   //visuals = inVisualsUID;
   
   ownerGroup = inOwnerGroup;
   
   if(rangeAttack)
   {
      visuals.Create(UID(2027160373, 1180917753, 1708178840, 2427383429), UID(2027160373, 1180917753, 1708178840, 2427383429), 
                     VecI(4, 1, 4), VecI(4, 2, 2), PURPLE, CYAN, 100, 30);
      visuals.SetMain(projRad, 0.5f);
      //visuals.main.palette(true);
      //visuals.main.palette_image = UID(726838060, 1087954653, 3716951953, 3305490278);
      visuals.main.color = PURPLE;
      visuals.main.palette_image = PaletteFromColor(visuals.main.color);
      visuals.main.ang_vel = 5;
      visuals.main.vel_random = 0.5f;
      visuals.main.glue = 0.5f;
      
      visuals.SetSecondary(projRad, 1);
      visuals.main.palette(true);
      visuals.secondary.radius_random = 0.735f;
      visuals.secondary.radius_growth = 1.5f;
      visuals.secondary.vel_random = 0.08f; 
   }
      
}

void PlayerProj::SetSpeed(float inSpeed)
{
   speed = inSpeed;
}

void PlayerProj::CreateVisuals(C UID& inVisualsUID)
{
   
}

void PlayerProj::SetOwner(Game::Chr* inOwner)
{
   this->owner = inOwner;
}

void PlayerProj::Launch()
{
   //projBox.set(projRad, spawnPos);
   projBall.set(projRad, spawnPos);
   projActor.create(projBall, 1, &spawnPos, false).group(PROJ_AG);
   
   LogConsole(true);
   Log(S+"created proj actor\n");
   
   projActor.collision(false);
   //projActor.mass(0.08);
   projActor.mass(0.1f);   
   projActor.gravity(false);
   projActor.ccd(true);
   
   Vec dir = (targetPos-ownerPos) * speed;  // 
   projActor.addImpulse(dir);
   
   //projActor.addImpulse(targetPos);
   
/******************************************************************************/
   
   
}

void PlayerProj::Update()
{
   visuals.Update(Ball(projRad, projActor.pos()));
   
   LogConsole(true); Log(S+"PROJ UPDATE_______\n");
   
   if(Dist(playerCont[0].pos(), projActor.pos()) > D.viewRange())
   {
      visuals.Delete();
      if(rangeAttack) SpawnGhostDeath(projActor.pos(), projRad, 0.3f);
      
      projActor.del();
      isValid = false;
      
      LogConsole(true);
      Log(S+"Proj too far away\n");
      
      return;
   }
   
   if(!rangeAttack)
   {
      lifeTime -= Time.d();
      
      if(lifeTime <= 0)
      {
         visuals.Delete();
         if(rangeAttack) SpawnGhostDeath(projActor.pos(), projRad, 0.3f);
         
         projActor.del();
         isValid = false;
         return;
      }
   }
   
   
   
   PlayerProjHitDetection phd(T);
   //Physics.cuts(projActor.box(), phd);
   projActor.cuts(phd);
   
   if(!phd.collision) return;
   
   if(projActor.is() && projActor.cuts(IndexToFlag(SHIELD_AG)))
   {
      visuals.Delete();
      if(rangeAttack) SpawnGhostDeath(projActor.pos(), projRad, 0.3f);
      
      projActor.del();
      isValid = false;
      
      LogConsole(true);
      Log(S + "Proj hit SHIELD" + '\n');
      
      return;
   }
   
   switch(ownerGroup)
   {
      case PLAYER_AG:
         if(phd.hitFollower) return; // do i even need this?
         if(phd.hitEnemy)
         {
            if(phd.hitTarget) phd.hitTarget->UpdateHealth(CalculateFinalDamage(phd.hitTarget->resistElems, elems));
            Log(S + "Player hit enemy" + '\n');
         }
      break;
      
      case FOLLOWER_AG:
         if(phd.hitFollower) return;
         if(phd.hitPlayer) return;
         
         if(phd.hitEnemy)
         {
            if(phd.hitTarget) phd.hitTarget->UpdateHealth(CalculateFinalDamage(phd.hitTarget->resistElems, elems));
         }
      break;
      
      case ENEMY_AG:
         if(phd.hitEnemy) return;
         
         if(phd.hitPlayer)
         {  
            playerCont[0].UpdateHealth(CalculateFinalDamage(phd.hitTarget->resistElems, elems)); 
            isValid = false;
            LogConsole(true);
            Log(S + "Enemy hit player" + '\n');
         }
         
         if(phd.hitFollower)
         {
            phd.hitTarget->UpdateHealth(CalculateFinalDamage(phd.hitTarget->resistElems, elems));
            isValid = false;
            LogConsole(true);
            Log(S + "Enemy hit player" + '\n');
         }
         
         
      break;
   }
   
   if(!isValid || 
         (projActor.is() && projActor.cuts(~IndexToFlag(PROJ_AG) & ~IndexToFlag(PLAYER_AG) & ~IndexToFlag(SHIELD_AG))))
   {
      visuals.Delete();
      if(rangeAttack) SpawnGhostDeath(projActor.pos(), projRad, 0.3f);
      
      projActor.del();
      isValid = false;
      
      LogConsole(true);
      Log(S + "Proj hit obstacle" + '\n');
      
      return;
   }
   
   
}

void PlayerProj::Draw()
{
   switch(Renderer())
   {
      case RM_BLEND:
         //visuals.main.draw();
         visuals.secondary.draw();
      break;
      
      case RM_PALETTE:
         visuals.main.draw();
      break; 
   }
   
}

/******************************************************************************/
   PlayerProjHitDetection::PlayerProjHitDetection(PlayerProj& attackProj) : collision( false), hitPlayer( false), hitEnemy( false), hitFollower( false), projOwner( null), hitTarget( null)
   {
      projOwner = (attackProj.owner.valid() ? &attackProj.owner() : null);
   }
   bool PlayerProjHitDetection::hit(ActorInfo& actorInfo)
   {
      if(actorInfo.obj == projOwner) return true;
      //if(actorInfo.group == PROJ_AG) return true;

      if(actorInfo.group == PLAYER_AG)
      {
         hitPlayer = true;
         collision = true;
         hitTarget = (BaseCharacter*) actorInfo.obj;
         return true;
      }
      if(actorInfo.group == ENEMY_AG)
      {
         hitEnemy = true;
         collision = true;
         hitTarget = (BaseCharacter*) actorInfo.obj;
         return true;
      }
      if(actorInfo.group == FOLLOWER_AG)
      {
         hitFollower = true;
         collision = true;
         hitTarget = (BaseCharacter*) actorInfo.obj;
         return true;
      }
      
      return true;
   }
   PlayerProj& PlayerProj::operator=(const PlayerProj& rhs)
   {
      owner = rhs.owner;
      
      elems = rhs.elems;
   
      spawnPos    = rhs.spawnPos;
      ownerPos    = rhs.ownerPos;
      targetPos   = rhs.targetPos;
      
      projRad     = rhs.projRad;
      areaRad     = rhs.areaRad;
      lifeTime    = rhs.lifeTime;
      lifeTimeRef = rhs.lifeTimeRef;
      
      rangeAttack = rhs.rangeAttack;
      
      //visuals     = rhs.visuals;
      
      ownerGroup  = rhs.ownerGroup;
      
      speed       = rhs.speed;
      
      return *this;
   }
PlayerProjHitDetection::PlayerProjHitDetection() : collision( false), hitPlayer( false), hitEnemy( false), hitFollower( false), projOwner( null), hitTarget( null) {}

/******************************************************************************/
