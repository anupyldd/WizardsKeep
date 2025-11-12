/******************************************************************************/
/******************************************************************************/
class Enemy : public BaseCharacter
{
public:
   
    Enemy();
   ~Enemy();
   
   void Set(int inHealth, float inAttackRange, float inAggroRange, float inAttackWindup, float inAttackCooldown, 
            SpellElems& inResistElems, SpellElems& inProjElems, int inThreshold, float inTurnSpeed);
   
   void Roll();  
   void UpdateTargetValid();
   void RemoveDeadSpells();
   //void UpdateFacing();
   void UpdatePosInFront();
   
   void UpdateState();
   void FollowTarget();
   
   // status effects
   void Stun(float inDuration);
   void Burn(float inDuration);  // cancels out with wet
   void  Wet(float inDuration);  // cancels out with burning
   // fourth effect
   void StatusUpdate();             // updates counters on things like stun 

   
public:
   
   Memc<AttackProj>  projCont;
   SpellElems        projElems;  // enemy Spell type
   //SpellElems        elemType;   // enemy resists and weaknesses, moved to BaseCharacter
   
   int               enemyID;
   int               roll;
   int               threshold;
   
   float             aggroRange;
   float             attackRange;
   float             attackTime;       float attackTimeRef;     // how long an attack animation takes
   float             turnSpeed;
   float             attackWindup;     float attackWindupRef;
   float             attackCooldown;   float attackCooldownRef;
   
   float             deathAnimTimer ;
   
   bool              targetLocked;
   
   BaseCharacter*    targetPtr ;
   
   ENEMY_STATE       state;
   
   
   bool              dead ;  
   
   // status effects
   bool              stunned ;
   bool              burning ;
   bool              wet     ;
   // fourth effect
   
   float             stunDuration;
   float             burnDuration;
   float             wetDuration;
   
   
   float             wanderTimer     ,
                     wanderTimerRef  , 
                     wanderWalkTime  , 
                     wanderTurn      ,
                     newAngle;
                     
   Vec               posInfront;
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
