/******************************************************************************/
class EnemySpawnTrigger : public Game::Static
{
public:
   
    EnemySpawnTrigger();
   ~EnemySpawnTrigger();
   
   void create(Object& obj);
   bool update();
   
   void SpawnEnemies();
   bool TooClose(Vec& inPos);
   
public:
   
   bool isTriggered;
    
   
   int baseEnemyNum ;
   Memc<Vec> spawnPos;
   int beginID ;    // range in which it 
   int endID ;      // activates spawners (BEGIN AND END BOTH INCLUDED)
   
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
