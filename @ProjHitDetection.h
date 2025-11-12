/******************************************************************************/
/******************************************************************************/
// Hit detection callback
/******************************************************************************/
class ProjHitDetection : PhysCutsCallback
{
   bool collision       ;
   bool hitPlayer       ;
   bool hitEnemy        ;
   bool hitFollower     ;
   
   Game::Obj*      projOwner ;
   BaseCharacter* hitTarget ;
   
   
   ProjHitDetection(AttackProj& attackProj);
   
   virtual bool hit(ActorInfo& actorInfo);

public:
   ProjHitDetection();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
