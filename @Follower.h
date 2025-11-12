/******************************************************************************/
/******************************************************************************/
class Follower : public BaseCharacter
{
public:
   
    Follower();
   ~Follower();
   
   void Set(int inHealth, float inAttackRange, float inAggroRange, float inAttackWindup, float inAttackCooldown, 
            SpellElems& inResistElems, SpellElems& inProjElems);
   
   void UpdateState();
   void FollowPlayer();
   void FollowEnemy();
   void UpdateSpeed();
   
public:
   
   bool     targetLocked;
   
   float    attackRange;
   float    aggroRange;
   float    attackWindup;     float attackWindupRef;
   float    attackCooldown;   float attackCooldownRef;
   float    followerSpeed;
   float    offsetFromPlayer; // so that followers do not try to go to the exact same point
   
   Vec posInFront;
   Vec forwardDir;
   
   FOLLOWER_STATE          state;
   //EnemyManager::Target*   targetPtr;
   Enemy*                  targetPtr;
   Memc<AttackProj>        projCont;
   
   //SpellElems              resistElems;  // moved to BaseCharacter
   SpellElems              projElems;   
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
