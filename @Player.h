/******************************************************************************/
/******************************************************************************/
class Player : public BaseCharacter
{
public:
   
    Player();
   ~Player();
   
   void create(Object& obj);
   bool update();
   void animate();
   
   void Draw();
   void UpdateMovementClick();
      void MoveTo();
   void UpdateMovementTwinStick();
   void SnapToGround();
   void UpdatePosInFront();
   void UpdateMouseDir();
   
   void AddEmptySpell();
   void AddShape();
      void AddBeamShape();
      void AddShieldShape();
      void AddSpreadShape();
   void AddElement();
      void AddFireElem();
      void AddWaterElem();
      void AddGroundElem();
      void AddLightningElem();
      void ElementInteraction(); // checks stuff like water cancelling out fire
   void UpdateSpell();
   void UpdateSpellWheel();
   void UpdateCounters();
   void CalculateSpell();
   void Attack();
      void TurnToAttack(); // turns in the attack direction;
      void CreateSpell();  // contains all spell creation functions
         void CreateProjSpell(int inProjNum, float inSpeed);
         void CreateBeamSpell(int inBeamNum, float inDuration, float inOffsetStep=30);
         void CreateShieldSpell(int inShieldNum, int inHealth, float inDuration, bool inTrigger);
         void CreateShieldBeamFanSpell();
         void CreateUniqueSpell();
      void RemoveSpells();
      
public:
   
   //Memc<Spell>       spellCont;
   //Memc<BaseSpell>   spellCont;
   Memc<ProjSpell>            projSpellCont;
   Memc<BeamSpell>            beamSpellCont;
   Memc<ShieldSpell>          shieldSpellCont;
   Memc<ShieldBeamFanSpell>   shieldBeamFanCont;
   
   Memc<SPELL_ENTRY>          entryCont;  
   int EntryIndex(SPELL_ENTRY e);
   // CONT FOR UNIQUE SPELLS
   
public:
   
   SpellElems        spellElems;
   int               spellEntryCounter;
   int               elemCounter;
   int               shapeCounter;
   
   WIZARD_STATE      state;
   CASTING_STATE     castingState;
   //CONTROL_SCHEME    controlScheme = Click;
   
   bool              isAlive;
   bool              isRunning;

   Vec               mouseDir;
   Vec               forwardDir;
   Vec               posInFront;
   
   //float             playerSpeed;
   float             projSpeed      ;
   float             laserDuration  ;
   
private:

   SelectWheel       selectWheel;
   bool              selWheelOpen ;

   Motion            attackHandAnim, 
                     attackHold;
   float             attackTimer ;
   float             deathAnimTimer ;
   float             animBlendTime;
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
