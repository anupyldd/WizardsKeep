/******************************************************************************/
/******************************************************************************/
// Hit detection callback
/******************************************************************************/
class PlayerProjHitDetection : PhysCutsCallback
{
   bool collision       ;
   bool hitPlayer       ;
   bool hitEnemy        ;
   bool hitFollower     ;
   
   Game::Obj*      projOwner ;
   BaseCharacter* hitTarget ;
   
   
   PlayerProjHitDetection(PlayerProj& attackProj);
   
   virtual bool hit(ActorInfo& actorInfo);

public:
   PlayerProjHitDetection();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
