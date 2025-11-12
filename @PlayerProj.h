/******************************************************************************/
/******************************************************************************/
// Base projectile
/******************************************************************************/
class PlayerProj
{
public:
   
    PlayerProj();
    PlayerProj(const SpellElems& inElems, float inOffset,
               Vec& inSpawnPos, Vec& inOwnerPos, Vec& inTargetPos, 
               float inProjRad, float inAreaRad, float inLifeTime,
               bool inRangeAttack, CUSTOM_AG inOwnerGroup);
   ~PlayerProj();
   
   void Set(const SpellElems& inElems, float inOffset,
            Vec& inSpawnPos, Vec& inOwnerPos, Vec& inTargetPos, 
            float inProjRad, float inAreaRad, float inLifeTime,
            bool inRangeAttack, UID& inVisualsUID, CUSTOM_AG inOwnerGroup);   

   void SetSpeed(float inSpeed);
   
   void CreateVisuals(C UID& inVisualsUID);
            
   PlayerProj& operator=(const PlayerProj& rhs);

/******************************************************************************/
            
   
   void SetOwner(Game::Chr* inOwner);
   
   void Launch();
   
   void Update();
   
   void Draw();
   
public:
   
   Reference<Game::Chr>  owner;
   CUSTOM_AG            ownerGroup;
   
   /*ObjectPtr   visuals;
   long        spellID1, spellID2;     // used for custom UID
   Game.Obj*   prt = null; */
   BasicSpellParticles visuals;
   
   SpellElems  elems;
   
   Actor       projActor;
   Box         projBox;
   Ball        projBall;
   
   Vec         spawnPos;
   Vec         targetPos;
   Vec         ownerPos;  
   
   float       offset;
   float       projRad;
   float       areaRad;       // for AOE attacks
   float       speed ;
   float       lifeTime;   float lifeTimeRef;      // only affects the proj if not ranged
   
   bool        isValid ;
   bool        rangeAttack;   // if not range, then no visuals are used
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
