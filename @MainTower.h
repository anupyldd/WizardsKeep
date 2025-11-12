/******************************************************************************/
// THE MAIN WIZARD'S TOWER
class MainTower : public Game::Static
{
public:  // obj functions
   
   void create(Object& obj);
   
public:  // main tower specific actions
   
   void UpdateHealth(int inDamage);   
   void UpdateIsAlive();
   
private:
   
   int health;
   bool isAlive;
   
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
