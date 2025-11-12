/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
// THE MAIN WIZARD'S TOWER

// definitions

void MainTower::create(Object& obj)
{
   super::create(obj);
   
   if(Param *par = obj.findParam("Health"))  health  = par->asInt();
   if(Param *par = obj.findParam("IsAlive")) isAlive = par->asBool();
   
   actor.group(AG_TERRAIN);
}


void MainTower::UpdateHealth(int inDamage)
{
   health += inDamage;
}

void MainTower::UpdateIsAlive()
{
   isAlive = false;
}











/*
class MainTower : public Game::Obj
{
public:
    MainTower();
   ~MainTower();
   
   void create(Object &obj);
   bool update();
   
   UInt drawPrepare();
   void drawShadow();
   
   Vec    pos()            {return matrix.pos;}
   Matrix matrix()         {return matrix;}
   Matrix matrixScaled()   {return scaledMatrix;}
   
   void   pos(const Vec& pos);
   void   matrix(const Matrix& matrix); 
   
private:
   
   Matrix matrix, scaledMatrix;
   
   Vec            scale;
   MeshPtr        mesh;
   MaterialPtr    material;
   Actor          actor;
   PhysBodyPtr    phys;
   PathObstacle   obst;
   
   int   health;
   bool  isAlive;
}

// definitions

MainTower::MainTower()
   :
   health(100),
   isAlive(true)
{

}

MainTower::~MainTower()
{
   
}

void MainTower::create(Object &obj)
{
   scale = obj.scale3();
   mesh = obj.mesh();
   // meterial
   phys = obj.phys();
   
   matrix = obj.matrix.final  
   
   
   if(Param *par = obj.findParam("Health"))  health  = par.asInt();
   if(Param *par = obj.findParam("IsAlive")) isAlive = par.asBool();
   
}
*/

































/******************************************************************************/
