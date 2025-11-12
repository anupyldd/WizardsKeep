/******************************************************************************/
/******************************************************************************/
class Spell
{
public:
   
   // init
    Spell();
    Spell(uint inWater, uint inFire, uint inGround, uint inEnergy, uint inDamage);
   ~Spell();
   
   //void create(Object& obj);
   
   void SpawnSpell();      // includes copying and creating the object
   void SetOwner(Game::Chr* inOwner);
   
   // fill, UNUSED
   void FillShape(SPELL_SHAPE inShape);
   void FillElems(SPELL_ELEMENT inElem);
   
   // copy info from wiz
   void CopyInfo();
   
   // create actors based on shape
   void CreateActorShield();          // creates shield shape actor
   void CreateActorBeam();            // creates beam shape actor
   void CreateActorFan();             // creates fan shape actor
   void CreateActorBasic();           // creates basic shape actor
   void CreateActorShieldBeam();      // creates shield beam shape actor
   void CreateActorShieldFan();       // creates shield fan shape actor
   void CreateActorBeamFan();         // creates beam fan shape actor
   void CreateActorShieldBeamFan();   // creates shield beam fan shape actor
   
   // update
   bool Update();
   
   bool UpdateActorShield();          // updates shield shape actor
   bool UpdateActorBeam();            // updates beam shape actor
      void UpdateActorBeamGraphics(Vec& inBeamEndPoint);
   bool UpdateActorFan();             // updates fan shape actor
   bool UpdateActorBasic();           // updates basic shape actor
   bool UpdateActorShieldBeam();      // updates shield beam shape actor
   bool UpdateActorShieldFan();       // updates shield fan shape actor
   bool UpdateActorBeamFan();         // updates beam fan shape actor
      void UpdateActorBeamFanGraphics(Vec& inEndPoint1,  Vec& inEndPoint2, Vec& inEndPoint3);
   bool UpdateActorShieldBeamFan();   // updates shield beam fan shape actor
   
   void UpdateSpellIsValid();
      
   // draw
   void Draw();
   
   void DrawActorShield();          // draws shield shape actor
   void DrawActorBeam();            // draws beam shape actor
   void DrawActorFan();             // draws fan shape actor
   void DrawActorBasic();           // draws basic shape actor
   void DrawActorShieldBeam();      // draws shield beam shape actor
   void DrawActorShieldFan();       // draws shield fan shape actor
   void DrawActorBeamFan();         // draws beam fan shape actor
   void DrawActorShieldBeamFan();   // draws shield beam fan shape actor
   
public:

   int groupReturn;
   
   ActorInfo info;

   int enemyIndex ;
   
   Vec spellTarget;
   
   bool actorIs;   // true if any actor is created
   
   
public:

   bool        spellIsValid;  // true while spell exists, needed for deleting spells
   
   SpellElems  elemsInfo;
   
   // basic
   Actor       projActor;     
   Ball        projBall;
   PhysMtrl    BasicSpellPhysMat;
   ObjectPtr   basicPrt ;
   long        spellID1, spellID2;     // used for custom UID
   Game::Obj*   prt;
   
   Reference<Game::ObjParticles>   particleRef;
   Game::ObjParticles part;
   
   // beam
   PhysHit        helperHit;
   PhysHit        beamHit;
   Vec            rayStart;
   Vec            rayEnd;
   ElectricityFx  beamFx1;
   ElectricityFx  beamFx2;
   ElectricityFx  beamFx3;
   
   // shield
   Actor       shieldActor;   // for shield types
   Actor       shieldBeamActor;
   float       shieldLifetime;
   float       shieldBeamLifetime;
   
   // shield + fan
   Actor       shieldFanActor;
   float       shieldFanLifetime;
   Memc<Actor> shieldFanParts;

   // fan
   const uint  fanProjNum ;
   Memc<Actor> fanProj;
   Mems<long>  fanSpellID;    // used for fan pellets
   
   // fan + beam
   Vec         dirLeft;
   Vec         dirRight;
   //PhysHit     helperHit;
   //PhysHit     beamHit;
   //Vec         rayStart;
   //Vec         rayEnd;

   float       projRad;
   float       areaRad;   // for AOE attacks
   float       damage;   
   float       speed;
   
   double      spawnTime;
   
   bool        isLaunched;
   
   Vec         direction;
   
private:
  
   Reference<Game::Chr> owner;
   
   class SpellHitDetection : PhysCutsCallback
   {
      bool collision ;
      Game::Obj* spellOwner ;
      Memc<BaseCharacter*> enemies;
      
      SpellHitDetection(Spell& spell);
      
      virtual bool hit(ActorInfo& actorInfo);

public:
   SpellHitDetection();
   };
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
