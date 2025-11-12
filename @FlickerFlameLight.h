/******************************************************************************/
class FlickerFlameLight : public Game::ObjLightPoint
{
public:
   
   float rangeRef;
   Vec   posRef;
   float timer ,
         timerRef ;
   Ball  b;    
   
   virtual void create(Object &obj);
   
   virtual Bool update();


public:
   FlickerFlameLight();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
