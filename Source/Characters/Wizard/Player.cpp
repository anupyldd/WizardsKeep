/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

   const float playerWalkSpeed = 150;
   const float playerRunSpeed  = 450;
   
/******************************************************************************/


Player::Player()
   :
   isAlive(true),
   spellEntryCounter(0), projSpeed( 0.01f), laserDuration( 5.0f), selWheelOpen( false), attackTimer( 0.8f), deathAnimTimer( 0)
{
   health = 100;
   healthRef = 100;
   castingState = HasEmptySpell;
   
   spellElems.ClearElems();
}

Player::~Player()
{
   
}

void Player::create(Object& obj)
{
   super::create(obj);
   
   ctrl.actor.group(PLAYER_AG);
   ctrl.actor.mass(10);
   
   selectWheel.Init();
   
   LogConsole(true);
   Log(S + "Player created" + '\n');
}

bool Player::update()
{
   //if(Kb.bp(KB_ENTER)) SwitchControlScheme();      // TODO MOVE THIS TO SETTINGS !!!
   
   //if(Kb.b(KB_C)) health -= 1;
   //if(Kb.b(KB_V)) health += 1;
   
   if(health <= 0)
   {
      deathAnimTimer += Time.d();
      state = DEATH;
   }
   
   if(state != DEATH)
   {
      switch(GeneralSettingsMenu::ctrlScheme)
      {
         case Click:
            UpdateMovementClick();
            UpdatePosInFront();
            UpdateMouseDir();
            UpdateSpell();
         break;
         
         case TwinStick:
            UpdateMovementTwinStick();
            UpdatePosInFront();
            UpdateMouseDir();
            UpdateSpell();
         break;
      }
      
      //SnapToGround();
   }
   
   animate();
   
   return super::update();
}

void Player::animate()
{
   skel.clear();  
   //super.animate();
   // REPLACE DUPLICATES LATER

   switch(state)
   {
      case IDLE:
         skel.animate(UID(3961945132, 1155103528, 3277622948, 1128987600), Time.time());
      break;
      
      case IDLE_CAST:
         skel.animate(UID(3961945132, 1155103528, 3277622948, 1128987600), Time.time());
      break;
      
      case WALK:
         skel.animate(UID(1349897138, 1190757028, 4030197677, 1599273523), Time.time());
      break;
         
      case WALK_CAST:
         skel.animate(UID(1349897138, 1190757028, 4030197677, 1599273523), Time.time());
      break;
      
      case RUN:
         skel.animate(UID(307785362, 1193059211, 2101095605, 4053067039), Time.time());
      break;
      
      case RUN_CAST:
         skel.animate(UID(307785362, 1193059211, 2101095605, 4053067039), Time.time());
      break;
      
      case TALK:
         skel.animate(UID(609524106, 1104510563, 3820391074, 3950803328), Time.time());
      break;
      
      case DEATH:
         skel.animate(UID(2321903055, 1248288459, 1803950976, 1838547356), deathAnimTimer);
      break;
      
      default:
      break;
   }
   
   skel.animateReplace(attackHandAnim);
   attackHandAnim.updateAuto(5, 2.5f, 0.8f);
   
   skel.animateReplace(attackHold);
   float s = 1;
   if(SpellManager::spellActive)
   {
      TurnToAttack();
      if(attackHold.time > 0.1f) s = 0.1f;
   }
   attackHold.updateAuto(2.5f, 2.5f, s);
   
   skel.updateMatrix().updateEnd();
}

void Player::Draw()
{
   selectWheel.Draw();
}

void Player::UpdateMovementClick()
{
   if(SpellManager::spellActive)
   {
      speed = 0;
      return;
   }
   
   if(Keys::Press(Keys::CK_MOVE))
   {
      state = WALK;
      isRunning = false;
      MoveTo();
   }
   if(Keys::Double(Keys::CK_MOVE))
   {
      state = RUN;
      isRunning = true;
      MoveTo();
   }
   
   if(!action)
   {
      state = IDLE;
   }
}

void Player::MoveTo()
{
   if(isRunning) speed = playerRunSpeed * Time.d();
   else speed = playerWalkSpeed * Time.d();
   
   
   Vec pos, dir;
   ScreenToPosDir(Ms.pos(), pos, dir);
   PhysHit physHit;
   
   if(Physics.ray(pos, dir*D.viewRange(), &physHit, ~IndexToFlag(SHIELD_AG))) // if ray hit something
   {
      actionMoveTo(mouseDir);
   }
}


void Player::UpdateMovementTwinStick()
{
   double camYaw   = ActiveCam.yaw;
   float  turnStep = 0.2f;              // how quickly player turns
   
   //if(Kb.b(KB_W) || Kb.b(KB_A) || Kb.b(KB_S) || Kb.b(KB_D))
   if((Keys::Down(Keys::TS_UP) || Keys::Down(Keys::TS_DOWN) || Keys::Down(Keys::TS_LEFT) || Keys::Down(Keys::TS_RIGHT))
      && !SpellManager::spellActive)
   {
      if(Keys::Down(Keys::TS_RUN))
      {
         speed = playerRunSpeed * Time.d();
         state = RUN;
      }
      else
      {
         speed = playerWalkSpeed * Time.d();
         state = WALK;
      }
      
      if(Keys::Down(Keys::TS_UP) && Keys::Down(Keys::TS_LEFT))
      {
         angle.x = LerpAngle(angle.x, camYaw+PI_4, turnStep); 
      }
      else if(Keys::Down(Keys::TS_UP) && Keys::Down(Keys::TS_RIGHT))
      {
         angle.x = LerpAngle(angle.x, camYaw-PI_4, turnStep);
      }
      else if(Keys::Down(Keys::TS_DOWN) && Keys::Down(Keys::TS_LEFT))
      {
         angle.x = LerpAngle(angle.x, camYaw+PI_2+PI_4, turnStep); 
      }
      else if(Keys::Down(Keys::TS_DOWN) && Keys::Down(Keys::TS_RIGHT))
      {
         angle.x = LerpAngle(angle.x, camYaw-PI_2-PI_4, turnStep);  
      }
      else if(Keys::Down(Keys::TS_UP))
      {
         angle.x = LerpAngle(angle.x, camYaw, turnStep);
      }
      else if(Keys::Down(Keys::TS_LEFT))
      {
         angle.x = LerpAngle(angle.x, camYaw+PI_2, turnStep);
      }
      else if(Keys::Down(Keys::TS_DOWN))
      {
         angle.x = LerpAngle(angle.x, camYaw+PI, turnStep);
      }
      else if(Keys::Down(Keys::TS_RIGHT))
      {
         angle.x = LerpAngle(angle.x, camYaw-PI_2, turnStep);
      }
      
      input.move.z = 1;
   }
   else
   {
      input.move = VecI(0, 0, 0);
      input.turn = VecI2(0, 0);
      state = IDLE;
   }
}

void Player::SnapToGround()
{
   PhysHit hit;
   if(Physics.ray(ctrl.actor.pos(), Vec(0, -1, 0), &hit, ~IndexToFlag(PLAYER_AG)))
   {
      if((pos().y - hit.plane.pos.y) > 0.3f)
      {
         pos(hit.plane.pos);
      }
   }
}

void Player::UpdatePosInFront()
{
   
   Vec   dir      = mouseDir - ctrl.center();
   float rotAngle = Angle(dir.zx());
   
   forwardDir = Vec(0, 0, 1);
   forwardDir.rotateY(rotAngle);
   forwardDir.normalize();
   posInFront = ctrl.center() + forwardDir;
   
}

void Player::UpdateMouseDir()
{
   PhysHit  physHit;
   Vec      mPos, mDir;
   ScreenToPosDir(Ms.pos(), mPos, mDir);
   
   if(Physics.ray(mPos, mDir*D.viewRange(), &physHit, 
                  ~IndexToFlag(PLAYER_AG) & ~IndexToFlag(FOLLOWER_AG) & ~IndexToFlag(ENEMY_AG) & ~IndexToFlag(SHIELD_AG))) 
   {
      
      mouseDir = physHit.plane.pos;
      mouseDir.y = ctrl.center().y;
   }
}
      
void Player::AddEmptySpell()
{
   
}

void Player::AddShape()
{
      if(Keys::Press(Keys::CK_SHIELD))
      {
         AddShieldShape();
      }
      if(Keys::Press(Keys::CK_BEAM))
      {
         AddBeamShape();
      }
      if(Keys::Press(Keys::CK_SPREAD))
      {
         AddSpreadShape();
      }
}

void Player::AddBeamShape()
{
   if((castingState == HasEmptySpell || castingState == IsCasting) && elemCounter == 0 && !SpellManager::spellActive)
   {
      if(!spellElems.beamShape)
      {
         spellElems.beamShape = true;
         castingState = IsCasting;
         entryCont.add(BEAM_ENTRY);
         
         LogConsole(true);
         Log(S + "Added beam" + '\n');
      }
   }
}

void Player::AddShieldShape()
{
   if((castingState == HasEmptySpell || castingState == IsCasting) && elemCounter == 0 && !SpellManager::spellActive)
   {
      if(!spellElems.shieldShape)
      {
         spellElems.shieldShape = true;
         castingState = IsCasting;
         entryCont.add(SHIELD_ENTRY);
         
         LogConsole(true);
         Log(S + "Added shield" + '\n');
      }
   }
}

void Player::AddSpreadShape()
{
   if((castingState == HasEmptySpell || castingState == IsCasting) && elemCounter == 0 && !SpellManager::spellActive)
   {
      if(!spellElems.fanShape)
      {
         spellElems.fanShape = true;
         castingState = IsCasting;
         entryCont.add(SPREAD_ENTRY);
         
         LogConsole(true);
         Log(S + "Added fan" + '\n');
      }
   }
}

void Player::AddElement()
{
   if(SpellManager::spellActive) return;
   
   if(Keys::Press(Keys::CK_WATER))   // water
   {
      AddWaterElem();
   }
   if(Keys::Press(Keys::CK_FIRE))   // fire
   {
      AddFireElem();
   }
   if(Keys::Press(Keys::CK_GROUND))   // ground
   {
      AddGroundElem();
   }
   if(Keys::Press(Keys::CK_ENERGY))   // energy
   {
      AddLightningElem();
   }
   
}

void Player::AddFireElem()
{
   if(castingState == HasEmptySpell) castingState = IsCasting;
   if(spellEntryCounter < Global::SPELL_ENTRY_LIMIT)
   {
      //elemGui.SetElem(FIRE_ENTRY);
      spellElems.fire++;
      entryCont.add(FIRE_ENTRY);
      
      LogConsole(true);
      Log(S + "Added fire" + '\n');
   }
}

void Player::AddWaterElem()
{
   if(castingState == HasEmptySpell) castingState = IsCasting;
   if(spellEntryCounter < Global::SPELL_ENTRY_LIMIT)
   {
      //elemGui.SetElem(WATER_ENTRY);
      spellElems.water++;
      entryCont.add(WATER_ENTRY);
      
      LogConsole(true);
      Log(S + "Added water" + '\n');
   }
}

void Player::AddGroundElem()
{
   if(castingState == HasEmptySpell) castingState = IsCasting;
   if(spellEntryCounter < Global::SPELL_ENTRY_LIMIT)
   {
      //elemGui.SetElem(GROUND_ENTRY);
      spellElems.ground++;
      entryCont.add(GROUND_ENTRY);
      
      LogConsole(true);
      Log(S + "Added ground" + '\n');
   }
}

void Player::AddLightningElem()
{
   if(castingState == HasEmptySpell) castingState = IsCasting;
   if(spellEntryCounter < Global::SPELL_ENTRY_LIMIT)
   {
      //elemGui.SetElem(ENERGY_ENTRY);
      spellElems.energy++;
      entryCont.add(ENERGY_ENTRY);
      
      LogConsole(true);
      Log(S + "Added energy" + '\n');
   }
}

void Player::ElementInteraction()
{
   if(spellElems.water > 0 && spellElems.fire > 0)
   {
      spellElems.water--;
      spellElems.fire--;
      
      entryCont.remove(EntryIndex(WATER_ENTRY), true);
      entryCont.remove(EntryIndex(FIRE_ENTRY), true);
      
      LogConsole(true);
      Log(S + "Water and Fire cancelled out" + '\n');
   }
   
   if(spellElems.ground > 0 && spellElems.energy > 0)
   {
      spellElems.ground--;
      spellElems.energy--;
      
      entryCont.remove(EntryIndex(GROUND_ENTRY), true);
      entryCont.remove(EntryIndex(ENERGY_ENTRY), true);
      
      LogConsole(true);
      Log(S + "Ground and Energy cancelled out" + '\n');
   }
}

void Player::UpdateSpell()
{
   if(GeneralSettingsMenu::ctrlScheme==Click)
   {
      //AddEmptySpell();
      AddShape();
      AddElement();
      ElementInteraction();
      UpdateCounters();
      Attack();
   }
   else
   {
      UpdateSpellWheel();
   }
   
   REPA(projSpellCont)
   {
      if(projSpellCont[i].valid) projSpellCont[i].Update();
      else projSpellCont.remove(i, true);
   }
   REPA(beamSpellCont)
   {
      if(beamSpellCont[i].valid) beamSpellCont[i].Update();
      else beamSpellCont.remove(i, true);
   }
   REPA(shieldBeamFanCont)
   {
      if(shieldBeamFanCont[i].valid) shieldBeamFanCont[i].Update();
      else shieldBeamFanCont.remove(i, true);
   }
}

void Player::UpdateSpellWheel()
{
   if(!selWheelOpen && Keys::Press(Keys::TS_WHEEL))
   {
      selectWheel.ToggleVisibility();
      selWheelOpen = true;
   }
   
   if(selWheelOpen && Keys::Down(Keys::TS_WHEEL))
   {
      selectWheel.Update();
      ElementInteraction();
   }
   else if(selWheelOpen)
   {
      selectWheel.ToggleVisibility();
      selWheelOpen = false;
   }

   UpdateCounters();
   Attack();
}

void Player::UpdateCounters()
{
   shapeCounter = spellElems.shieldShape + spellElems.beamShape + spellElems.fanShape;
   elemCounter  = spellElems.water + spellElems.fire + spellElems.ground + spellElems.energy;
   spellEntryCounter = shapeCounter + elemCounter;
}

void Player::CalculateSpell()
{
   if(spellElems.shieldShape && spellElems.beamShape && spellElems.fanShape) spellElems.finalShape        = ShieldBeamFanShape;
   else if(spellElems.shieldShape && spellElems.beamShape && !spellElems.fanShape) spellElems.finalShape  = ShieldBeamShape;
   else if(spellElems.shieldShape && !spellElems.beamShape && spellElems.fanShape) spellElems.finalShape  = ShieldFanShape;
   else if(!spellElems.shieldShape && spellElems.beamShape && spellElems.fanShape) spellElems.finalShape  = BeamFanShape;
   else if(spellElems.shieldShape && !spellElems.beamShape && !spellElems.fanShape) spellElems.finalShape = ShieldShape;
   else if(!spellElems.shieldShape && spellElems.beamShape && !spellElems.fanShape) spellElems.finalShape = BeamShape;
   else if(!spellElems.shieldShape && !spellElems.beamShape && spellElems.fanShape) spellElems.finalShape = FanShape;
   else spellElems.finalShape = BasicShape;
}

void Player::Attack()
{
   if((GeneralSettingsMenu::ctrlScheme == Click       && Keys::Press(Keys::CK_ATTACK) && elemCounter > 0) || 
      (GeneralSettingsMenu::ctrlScheme == TwinStick   && Keys::Press(Keys::TS_ATTACK) && elemCounter > 0  && !selWheelOpen))
      {
         CalculateSpell();
         
         LogConsole(true);
         Log(S + "Calculated spell stats" + '\n');
         
         CreateSpell();
         
         
         castingState = HasEmptySpell;
         spellElems.ClearElems();
         elemGui.Clear();
         entryCont.clear();
      }
}

void Player::TurnToAttack()
{
   //Vec2 rotateAngle(pos().z - mouseDir.z, mouseDir.x - pos().x); 
   Vec ang = mouseDir - ctrl.center();
   angle.x = -Angle(ang.zx());
}

void Player::CreateSpell()
{
   switch(spellElems.finalShape)
      {
         case BasicShape:
            CreateProjSpell(1, projSpeed);
            attackHandAnim.set(skel, UID(1682037479, 1320350873, 622849441, 1193666469));
         break;
         
         case FanShape:
            CreateProjSpell(5, projSpeed); 
            attackHandAnim.set(skel, UID(1682037479, 1320350873, 622849441, 1193666469)); 
         break;
         
         case BeamShape:
            CreateBeamSpell(1, laserDuration);
            attackHold.set(skel, UID(2274641902, 1141951799, 564755085, 3129142061));
         break;
         
         case ShieldShape:
            CreateShieldSpell(4, 10, 5, false);
            attackHandAnim.set(skel, UID(1682037479, 1320350873, 622849441, 1193666469));
         break;
         
         case BeamFanShape:
            CreateBeamSpell(5, laserDuration);
            attackHold.set(skel, UID(2274641902, 1141951799, 564755085, 3129142061));
         break;
         
         case ShieldFanShape:
            CreateShieldSpell(12, 10, 5, false);
            attackHandAnim.set(skel, UID(1682037479, 1320350873, 622849441, 1193666469));
         break;
         
         case ShieldBeamShape:
            CreateShieldSpell(4, 10, 5, true);
            attackHandAnim.set(skel, UID(1682037479, 1320350873, 622849441, 1193666469));
         break;
         
         case ShieldBeamFanShape:
            CreateShieldBeamFanSpell();
            attackHandAnim.set(skel, UID(1682037479, 1320350873, 622849441, 1193666469));
         break;
         
         default:
            LogConsole(true);
            Log(S+"Something is wrong with spell shape\n");
         break;
      }
}

void Player::CreateProjSpell(int inProjNum, float inSpeed)
{
              
   projSpellCont.New();
   projSpellCont.last().SetElems(spellElems);
   projSpellCont.last().Set(inProjNum, inSpeed);
   
   LogConsole(true);
   Log(S + "Basic attack started" + '\n');
}

void Player::CreateBeamSpell(int inBeamNum, float inDuration, float inOffsetStep)
{
   beamSpellCont.New();
   beamSpellCont.last().SetElems(spellElems);
   beamSpellCont.last().Set(inBeamNum, inDuration, inOffsetStep);
   
   SpellManager::spellActive = true;
   
   LogConsole(true);
   if(inBeamNum == 1) Log(S + "Beam attack started" + '\n');
   else Log(S + "Beam-Spread attack started" + '\n');
}

void Player::CreateShieldSpell(int inShieldNum, int inHealth, float inDuration, bool inTrigger)
{
   shieldSpellCont.New();
   shieldSpellCont.last().SetElems(spellElems);
   shieldSpellCont.last().Set(inShieldNum, inHealth, inDuration, inTrigger);
   
   LogConsole(true);
   Log(S + "Shield attack started" + '\n');
}

void Player::CreateShieldBeamFanSpell()
{
   shieldBeamFanCont.New();
   shieldBeamFanCont.last().SetElems(spellElems);
   shieldBeamFanCont.last().Set(12, 12, 100, 5);
   
   LogConsole(true);
   Log(S + "Shield Beam Fan attack started" + '\n');
}

void Player::CreateUniqueSpell()
{
   
}

void Player::RemoveSpells()
{
   REPA(projSpellCont)
   {
      if(!projSpellCont[i].valid)
      {
         projSpellCont.remove(i, true);
      }
   }
}


/******************************************************************************/

/******************************************************************************/
   int Player::EntryIndex(SPELL_ENTRY e)
   {
      REPA(entryCont)
      {
         if(entryCont[i]==e)return i;
      } 
      return -1;
   }
/******************************************************************************/
