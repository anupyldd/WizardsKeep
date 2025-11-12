/******************************************************************************/
class EnemySpawner : public Game::Static
{
public:
   
    EnemySpawner();
   ~EnemySpawner();
   
   void create(Object& obj);
   bool update();
   
   void SpawnEnemy();
   
public:
   
   ENEMY_TYPE  spawnEnemyType ;
   int         spawnerID ;
   ObjectPtr   enemyPtr ;
   bool        enemySpawned ;
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
