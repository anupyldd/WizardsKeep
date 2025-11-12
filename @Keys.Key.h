/******************************************************************************/
namespace Keys{
/******************************************************************************/
/******************************************************************************/
   struct Key
   {
      Key(const Key& src);    
      Key(KB_KEY inKb);       
      Key(int    inMs);       
      Key(const Str& inTag);
      Key& operator=(const Key& rhs);
      bool operator==(const Key& rhs) const;
      
      Str      tag   ;
      KB_KEY   kb    ;
      int      ms    ;

public:
   Key();
   };
/******************************************************************************/
} // namespace Keys
/******************************************************************************/
/******************************************************************************/
namespace Keys
{
   extern Key PAUSE      ;
   extern const Key*   PAUSE_DEFAULT       ;
   extern Key CK_MOVE    ;
   extern const Key*   CK_MOVE_DEFAULT     ;
   extern Key CK_ATTACK  ;
   extern const Key*   CK_ATTACK_DEFAULT   ;
   extern Key CK_CAM_ROT ;
   extern const Key*   CK_CAM_ROT_DEFAULT  ;
   extern Key CK_INTERACT;
   extern const Key*   CK_INTERACT_DEFAULT ;
   extern Key CK_WATER   ;
   extern const Key*   CK_WATER_DEFAULT    ;
   extern Key CK_FIRE    ;
   extern const Key*   CK_FIRE_DEFAULT     ;
   extern Key CK_GROUND  ;
   extern const Key*   CK_GROUND_DEFAULT   ;
   extern Key CK_ENERGY  ;
   extern const Key*   CK_ENERGY_DEFAULT   ;
   extern Key CK_BEAM    ;
   extern const Key*   CK_BEAM_DEFAULT     ;
   extern Key CK_SHIELD  ;
   extern const Key*   CK_SHIELD_DEFAULT   ;
   extern Key CK_SPREAD  ;
   extern const Key*   CK_SPREAD_DEFAULT   ;
   extern Key TS_UP      ;
   extern const Key*   TS_UP_DEFAULT       ;
   extern Key TS_DOWN    ;
   extern const Key*   TS_DOWN_DEFAULT     ;
   extern Key TS_LEFT    ;
   extern const Key*   TS_LEFT_DEFAULT     ;
   extern Key TS_RIGHT   ;
   extern const Key*   TS_RIGHT_DEFAULT    ;
   extern Key TS_WHEEL   ;
   extern const Key*   TS_WHEEL_DEFAULT    ;
   extern Key TS_ATTACK  ;
   extern const Key*   TS_ATTACK_DEFAULT   ;
   extern Key TS_CAM_ROT ;
   extern const Key*   TS_CAM_ROT_DEFAULT  ;
   extern Key TS_INTERACT;
   extern const Key*   TS_INTERACT_DEFAULT ;
   extern Key TS_RUN     ;
   extern const Key*   TS_RUN_DEFAULT      ;
   extern const Key INVALID_KEY;
} // namespace Keys
/******************************************************************************/
