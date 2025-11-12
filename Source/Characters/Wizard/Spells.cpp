/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/



/******************************************************************************/

Spell::Spell()
   :
   projRad(0),
   areaRad(),
   damage(0),
   speed(0),
   isLaunched(false),
   spellIsValid(true),
   shieldLifetime(5),
   shieldBeamLifetime(5),
   shieldFanLifetime(5), enemyIndex( -1), basicPrt( UID(797620650, 1074113775, 3188425890, 3611106073)), fanProjNum( 10)
{
   elemsInfo.shieldShape  = false;
   elemsInfo.beamShape    = false;
   elemsInfo.fanShape     = false;
   elemsInfo.basicShape   = false;
   
   elemsInfo.water   = 0;
   elemsInfo.fire    = 0;
   elemsInfo.ground  = 0;
   elemsInfo.energy  = 0;
   
   elemsInfo.finalShape = NoShape;
   
   // for unique spell id's
   spellID1 = Random(1, 1000);
   spellID2 = Random(1, 1000);
   
   for(int i = 0; i < fanProjNum; i++)
   {
      fanSpellID.add(Random(1001, 3000));
   }
}



Spell::Spell(uint inWater, uint inFire, uint inGround, uint inEnergy, uint inDamage)
   :
   spellIsValid(true), enemyIndex( -1), basicPrt( UID(797620650, 1074113775, 3188425890, 3611106073)), fanProjNum( 10)
{
   elemsInfo.water  = inWater;
   elemsInfo.fire   = inFire;
   elemsInfo.ground = inGround;
   elemsInfo.energy = inEnergy;
   elemsInfo.damage = inDamage;
   
   spellID1 = Random(1, 1000);
   spellID2 = Random(1, 1000);
   
   for(int i = 0; i < fanProjNum; i++)
   {
      fanSpellID.add(Random(1001, 3000));
   }
}

Spell::~Spell()
{
   
}

bool Spell::Update()
{
   if(!spellIsValid)
   {
      return true;
   }
   
   switch(elemsInfo.finalShape)
   {
      case ShieldShape:
      UpdateActorShield();
      break;
      
      case BeamShape:
      UpdateActorBeam();
      break;
      
      case FanShape:
      UpdateActorFan();
      break;
      
      case BasicShape:
      UpdateActorBasic();
      break;
      
      case ShieldBeamShape:
      UpdateActorShieldBeam();
      break;
      
      case ShieldFanShape:
      UpdateActorShieldFan();
      break;
      
      case BeamFanShape:
      UpdateActorBeamFan();
      break;
      
      case ShieldBeamFanShape:
      UpdateActorShieldBeamFan();
      break;
      
      case NoShape:
      break;
      
      default:
      break;
   }
   
   UpdateSpellIsValid();
   
   
   return true;
}

// updating spells

bool Spell::UpdateActorShield()
{
   
   if(shieldActor.is()) shieldLifetime -= Time.d();
   
   if(shieldLifetime <= 0 && shieldActor.is())
   {
      //shieldLifetime = 5;
      shieldActor.del();
      spellIsValid = false;
      
      LogConsole(true);
      Log(S + "Shield deleted" + '\n');
   }
   
   return true;
}

bool Spell::UpdateActorBeam() // damn it actually works what the hell
{
   Vec beamEndPoint = VecZero;   // for graphics effect
   
   direction = playerCont[0].mouseDir;
   
   Vec centerPos = (direction + playerCont[0].ctrl.center()) / 2;
   
   if(Ms.b(0) && SpellManager::spellActive)
   {
      Vec bPos, bDir;
      ScreenToPosDir(Ms.pos(), bPos, bDir);
      
      // checks line of sight before dealing damage
      if(Physics.ray(bPos, bDir*D.viewRange(), &beamHit, ~PLAYER_AG))
      {
         LogConsole(true);
         Log(S+"Hit registered"+'\n');
         
         rayStart = playerCont[0].ctrl.center();
         rayEnd = beamHit.plane.pos;
         
         if(beamHit.group == ENEMY_AG)
         {
            if(Physics.ray(rayStart, rayEnd - rayStart, &helperHit, ~IndexToFlag(PLAYER_AG)))
            {
               if(helperHit.group == ENEMY_AG)
               {
                  //Enemy* enemy = (Enemy*)beamHit.obj;
                  BaseCharacter* enemy = (BaseCharacter*) beamHit.obj;
                  enemy->UpdateHealth(-1);
               }
               else
               {
                  Log(S+"No clear line of sight"+'\n');
               }
            }
         }
         
         PhysHit graphicsHit;
         if(Physics.ray(rayStart, rayEnd - rayStart, &graphicsHit, ~IndexToFlag(PLAYER_AG)))
         {
            beamEndPoint = graphicsHit.plane.pos + Vec(0, playerCont[0].ctrl.center().y, 0);
         }
      }
      
      if(beamEndPoint == VecZero) beamEndPoint = playerCont[0].ctrl.center();
      
      UpdateActorBeamGraphics(beamEndPoint);
   }
   else
   {
      SpellManager::spellActive = false;
      spellIsValid = false;
   }
   
   
   return true;
}

void Spell::UpdateActorBeamGraphics(Vec& inBeamEndPoint)
{
   beamFx1.original[0] = playerCont[0].ctrl.center();
   //beamFx1.original[1] = direction;
   beamFx1.original[1] = inBeamEndPoint;
   beamFx1.update();
   
   beamFx2.original[0] = playerCont[0].ctrl.center();
   //beamFx2.original[1] = direction;
   beamFx2.original[1] = inBeamEndPoint;
   beamFx2.update();
   
   beamFx3.original[0] = playerCont[0].ctrl.center();
   //beamFx3.original[1] = direction;
   beamFx3.original[1] = inBeamEndPoint;
   beamFx3.update();
}

bool Spell::UpdateActorFan()
{
   REPA(fanProj)
   {
      if(!fanProj[i].is())
      {
         continue;
      }
      
      if(Dist(fanProj[i].pos(), ActiveCam.at) > 100)  // maybe tweak the number according to camera settings
      {
         fanProj[i].del();
      }
      
      SpellHitDetection shd(T);
      if(fanProj[i].is()) Physics.cuts(fanProj[i].box(), shd);
      if(shd.collision)
      {
         REPA(shd.enemies)
         {
            //if(Enemy* enemy = CAST(Enemy, shd.enemies[i]))
            if(BaseCharacter* enemy = (BaseCharacter*) shd.enemies[i])
            {
               if(owner != enemy)
               {
                  enemy->UpdateHealth(-10);
                  fanProj[i].del();
                  //spellIsValid = false;
                  
                  LogConsole(true);
                  Log(S + "Fan pellet deleted" + '\n');
               }
            }
         }
      }
      if(fanProj[i].is() && fanProj[i].cuts(~IndexToFlag(PROJ_AG)))
      {
         fanProj[i].del();
         //if(spellIsValid) spellIsValid = false;
         
         LogConsole(true);
         Log(S + "Fan pellet deleted" + '\n');
      }
   }
   
   // checks if there are any pellets left
   int validPellets = 0;
   REPA(fanProj)
   {
      if(fanProj[i].is()) validPellets++;
   }
   if(validPellets == 0 && spellIsValid) spellIsValid = false;
   
   return true;
}

bool Spell::UpdateActorBasic()
{
   if(Dist(projActor.pos(), ActiveCam.at) > 100)  // maybe tweak the number according to camera settings
   {
      projActor.del();
      spellIsValid = false;
      //LogConsole(true);
      //Log("pellet too far");
   }
   
   SpellHitDetection shd(T);
   if(projActor.is()) Physics.cuts(projActor.box(), shd);
   if(shd.collision)
   {
      REPA(shd.enemies)
      {
         //if(Enemy* enemy = CAST(Enemy, shd.enemies[i]))
         if(BaseCharacter* enemy = (BaseCharacter*) shd.enemies[i])
         {
            if(owner != enemy)
            {
               enemy->UpdateHealth(-10);
               particlesCont.removeId(UID(spellID1, spellID2));
               projActor.del();
               spellIsValid = false;
               
               LogConsole(true);
               Log(S + "Basic deleted" + '\n');
            }
         }
      }
   }
   if(projActor.is() && projActor.cuts())
   {
      particlesCont.removeId(UID(spellID1, spellID2));
      projActor.del();
      if(spellIsValid) spellIsValid = false;
      
      LogConsole(true);
      Log(S + "Basic deleted" + '\n');
   }

   // draw particles
   if(projActor.is() && prt != null) prt->pos(projActor.pos());
   
   return true;
}

bool Spell::UpdateActorShieldBeam()
{
   if(shieldBeamActor.is()) shieldBeamLifetime -= Time.d();
   
   if(shieldBeamLifetime <= 0 && shieldBeamActor.is())
   {
      shieldBeamActor.del();
      spellIsValid = false;
      
      LogConsole(true);
      Log(S + "Shield-Beam deleted" + '\n');
   }
    
   if(shieldBeamActor.is()) Physics.reportTrigger(Global::TriggerReport);  
   
   return true;
}

bool Spell::UpdateActorShieldFan()
{
   int validParts = 0;
   REPA(shieldFanParts)
   {
      if(shieldFanParts[i].is()) validParts++;
   }
   
   if(validParts > 0)
   {
      shieldFanLifetime -= Time.d();
   }
   else
   {
      spellIsValid = false;
      
      LogConsole(true);
      Log(S + "Shield-Beam deleted" + '\n');
   }
   
   REPA(shieldFanParts)
   {
      if(shieldFanParts[i].is() && shieldFanLifetime <= 0)
      {
         shieldFanParts[i].del();
      }      
   }
   
   
   return true;
}

bool Spell::UpdateActorBeamFan()
{
   // update vectors
   // !!!for some unfathomable fucking reason they go into the fucking ground, both of them!!!
   direction = playerCont[0].mouseDir;
   dirLeft   = direction - playerCont[0].ctrl.center(); 
   dirLeft.y = playerCont[0].ctrl.center().y;
   dirLeft.rotateY(DegToRad(30));             
   
   dirRight   = direction - playerCont[0].ctrl.center();
   dirRight.y = playerCont[0].ctrl.center().y;
   dirRight.rotateY(DegToRad(330));            
   
   if(Ms.b(0) && SpellManager::spellActive)
   {
      
   }
   else
   {
      SpellManager::spellActive = false;
      spellIsValid = false;
   }
   
   return true;
}

bool Spell::UpdateActorShieldBeamFan()
{
   return true;
}

void Spell::UpdateSpellIsValid()
{
   
   
}


// spawning spells

void Spell::SpawnSpell()
{
   CopyInfo();
   
   switch(elemsInfo.finalShape)
   {
      case ShieldShape:
      CreateActorShield();
      break;
      
      case BeamShape:
      CreateActorBeam();
      break;
      
      case FanShape:
      CreateActorFan();
      break;
      
      case BasicShape:
      CreateActorBasic();
      break;
      
      case ShieldBeamShape:
      CreateActorShieldBeam();
      break;
      
      case ShieldFanShape:
      CreateActorShieldFan();
      break;
      
      case BeamFanShape:
      CreateActorBeamFan();
      break;
      
      case ShieldBeamFanShape:
      CreateActorShieldBeamFan();
      break;
      
      case NoShape:
      break;
      
      default:
      break;
   }
}

void Spell::SetOwner(Game::Chr* inOwner)
{
   this->owner = inOwner;
}

void Spell::FillShape(SPELL_SHAPE inShape)
{
   
}

void Spell::FillElems(SPELL_ELEMENT inElem)
{
   switch(inElem)
   {
      case WaterElem:
      elemsInfo.water++;
      break;
      
      case FireElem:
      elemsInfo.fire++;
      break;
      
      case GroundElem:
      elemsInfo.ground++;
      break;
      
      case EnergyElem:
      elemsInfo.energy++;
      break;
   }
}

void Spell::CopyInfo()
{
   if(Elms(playerCont))
   {
      elemsInfo.water      = playerCont[0].spellElems.water;
      elemsInfo.fire       = playerCont[0].spellElems.fire;
      elemsInfo.ground     = playerCont[0].spellElems.ground;
      elemsInfo.energy     = playerCont[0].spellElems.energy;
      elemsInfo.finalShape = playerCont[0].spellElems.finalShape;
      elemsInfo.damage     = playerCont[0].spellElems.damage;
      
      direction = playerCont[0].mouseDir;
   }
   
   LogConsole(true);
   Log(S + "Copied elem info from wizard" + '\n');
   
}

void Spell::CreateActorShield()  
{
   
   spawnTime = Time.time();
   
   // spawns only if has clear line of sight
   
   Vec rayStart(playerCont[0].ctrl.center());
   Vec rayEnd(direction);
   
   if(Physics.ray(rayStart, rayEnd - rayStart, &helperHit, 
         ~IndexToFlag(PLAYER_AG) & ~IndexToFlag(FOLLOWER_AG) & ~IndexToFlag(ENEMY_AG)))
   {
      LogConsole(true);
      Log(S+"No clear line of sight"+'\n');
   }
   else
   {
      Vec worldHeight(0, Game::World.hmHeight(Vec2(direction.x, direction.z), false), 0);
      shieldActor.create(Extent(Vec(2, 2, 0.2f), direction+worldHeight), 0).group(SHIELD_AG); //.ray(false)
      
      shieldActor.orn(playerCont[0].matrix().orn());
      
      shieldActor.freezeRot(true);
      shieldActor.freezePos(true);
      
      LogConsole(true);
      Log(S+"Created shield successfully"+'\n');
   }
}

void Spell::CreateActorBeam()
{
   SpellManager::spellActive = true;
   
   beamFx1.original.add(playerCont[0].ctrl.center());
   beamFx1.original.add(direction);
   beamFx1.radius = 0.03f;
   beamFx1.random_step = 0.6f;
   //beamFx1.middle_exponent = 5;
   beamFx1.frequency = 0.03f;
   beamFx1.random_radius = 0.1f;
   beamFx1.color = Color(0, 154, 255, 255);
   
   beamFx2.original.add(playerCont[0].ctrl.center());
   beamFx2.original.add(direction);
   beamFx2.radius = 0.01f;
   beamFx2.random_step = 0.8f;
   //beamFx2.middle_exponent = 5;
   beamFx2.frequency = 0.01f;
   beamFx2.random_radius = 0.2f;
   beamFx2.color = Color(0, 154, 255, 255);
   
   beamFx3.original.add(playerCont[0].ctrl.center());
   beamFx3.original.add(direction);
   beamFx3.radius = 0.02f;
   beamFx3.random_step = 0.5f;
   //beamFx3.middle_exponent = 5;
   beamFx3.frequency = 0.02f;
   beamFx3.random_radius = 0.15f;
   beamFx3.color = Color(0, 154, 255, 255);
   
   LogConsole(true);
   Log(S + "Created beam successfully" + '\n');
}

void Spell::CreateActorFan()
{
     
   
   for(int i = 0; i < fanProjNum; i++)
   {
      Vec spawnPos = playerCont[0].posInFront;
      fanProj.New().create(Ball(0.2f, spawnPos), 1,  &spawnPos, false).group(PROJ_AG);
      
      LogConsole(true);
      Log(S + "Created fan successfully" + '\n');
   }
   
   for(int i = 0; i < fanProjNum; i++) // so that projectiles dont bump into each other
   {
      for(int j = 0; j < fanProjNum; j++)
      {
         fanProj[i].ignore(fanProj[j]);
         fanProj[i].mass(0.03f);
         fanProj[i].gravity(false);
         fanProj[i].collision(false);
      }
   }
   
   for(int i = 0; i < fanProjNum; i++)
   {
      Vec target = Vec(direction.x + Random(-2, 1) * 1.9f, 0, direction.z + Random(-2, 1) * 1.9f) - playerCont[0].pos();
      //Vec target = Vec(direction.x + )
      target.normalize();
      
      fanProj[i].addImpulse(target * Vec(0.5f, 0, 0.5f));
   }
}

void Spell::CreateActorBasic()
{
   
   Vec spawnPos = playerCont[0].posInFront;
   projBall.set(0.2f, spawnPos);
   projActor.create(projBall, 1,  &spawnPos, false).group(PROJ_AG);
   projActor.collision(false);
   
   LogConsole(true);
   Log(S + "Created basic successfully" + '\n');

   projActor.mass(0.03f);  // maybe tweak later
   projActor.gravity(false);
   
   
   spellTarget = direction - playerCont[0].pos();
   
   spellTarget.normalize();
   projActor.addImpulse(spellTarget * Vec(0.5f, 0.1f, 0.5f));
   
   // graphics
   Game::World.objCreate(*basicPrt, projActor.matrix(), &UID(spellID1, spellID2));
   prt = Game::World.findObjById(UID(spellID1, spellID2));
}

void Spell::CreateActorShieldBeam() // roughly the same as a normal shield but acts as trigger
{
   spawnTime = Time.time();
   
   // spawns only if has clear line of sight
   
   Vec rayStart(playerCont[0].ctrl.center());
   Vec rayEnd(direction);
   
   if(Physics.ray(rayStart, rayEnd - rayStart, &helperHit, 
         ~IndexToFlag(PLAYER_AG) & ~IndexToFlag(FOLLOWER_AG) & ~IndexToFlag(ENEMY_AG)))
   {
      LogConsole(true);
      Log(S+"No clear line of sight"+'\n');
   }
   else
   {
      Vec worldHeight(0, Game::World.hmHeight(Vec2(direction.x, direction.z), false), 0);
      shieldBeamActor.create(Extent(Vec(2, 2, 0.2f), direction+worldHeight), 0).group(SHIELD_BEAM_TRIGGER_AG).ray(false);
      shieldBeamActor.trigger(true);
      
      shieldBeamActor.orn(playerCont[0].matrix().orn());
      
      shieldBeamActor.freezeRot(true);
      shieldBeamActor.freezePos(true);
      
      LogConsole(true);
      Log(S + "Created shield-beam successfully" + '\n');
   }                                
}                  

void Spell::CreateActorShieldFan()
{
   ActorShapes shieldShapes;
   Vec points[10];
   flt angles[10];
   
   REPA(points)
   {
      flt angle = Lerp(PI_2, -PI-PI_2, i/flt(Elms(points)-1)); 
      points[i].set(Cos(angle), 1, Sin(angle));
      angles[i] = angle;
   }
   
   REPA(points)
   {
      Tube part(0.8f, 2, playerCont[0].pos() + Vec(points[i])*Vec(2.5f, 1, 2.5f));
      shieldFanParts.New();
      
      shieldFanParts.last().create(part).group(SHIELD_AG);
      shieldFanParts.last().freezePos(true);
      shieldFanParts.last().freezeRot(true);
      //shieldShapes.add(part);    // wtf is that tube shape
   }
   
   Physics.ignore(SHIELD_AG, AG_TERRAIN, true);
   
   LogConsole(true);
   Log(S + "Created shield-fan successfully" + '\n');
   
   
}

void Spell::CreateActorBeamFan()
{
   Vec dir = direction - playerCont[0].pos();
   
   dirLeft  = dir.rotateY(DegToRad(30));   // after rotate dir stays rotated
   dirRight = dir.rotateY(DegToRad(300)); // so you rotate only by 300 deg, not 330
   
   SpellManager::spellActive = true;
}

void Spell::CreateActorShieldBeamFan()
{
   
}

// draw

void Spell::Draw()
{
   
   
   switch(elemsInfo.finalShape)
   {
      case ShieldShape:
      DrawActorShield();
      break;
      
      case BeamShape:
      DrawActorBeam();
      break;
      
      case FanShape:
      DrawActorFan();
      break;
      
      case BasicShape:
      DrawActorBasic();
      break;
      
      case ShieldBeamShape:
      DrawActorShieldBeam();
      break;
      
      case ShieldFanShape:
      DrawActorShieldFan();
      break;
      
      case BeamFanShape:
      DrawActorBeamFan();
      break;
      
      case ShieldBeamFanShape:
      DrawActorShieldBeamFan();
      break;
      
      case NoShape:
      break;
      
      default:
      break;
   }
}


void Spell::DrawActorBeam()
{
   if(SpellManager::spellActive)
   {
      beamFx1.draw();
      beamFx2.draw();
      beamFx3.draw();
   }
}


/******************************************************************************/
      Spell::SpellHitDetection::SpellHitDetection(Spell& spell) : collision( false), spellOwner( null)
      {
         spellOwner = (spell.owner.valid() ? &spell.owner() : null);
      }
      bool Spell::SpellHitDetection::hit(ActorInfo& actorInfo)
      {
         
         if(actorInfo.obj != spellOwner)
         {
            collision = true;
            //if(actorInfo.group == ENEMY_AG) enemies.add((Enemy*)actorInfo.obj);
            if(actorInfo.group == ENEMY_AG) enemies.add((BaseCharacter*) actorInfo.obj);
         }
         return true;
      }
Spell::SpellHitDetection::SpellHitDetection() : collision( false), spellOwner( null) {}

/******************************************************************************/
