/******************************************************************************/
class LevelChangeTrigger : public Game::Static
{
public:
   
   bool active ;
   bool part ;
   Str  next;
   
   void create(Object& obj);
   
   bool update();
   
   void Activate();
   
   void SwitchLevel();
   
   

public:
   LevelChangeTrigger();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
