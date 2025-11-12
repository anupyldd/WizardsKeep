/******************************************************************************/
namespace Keys
{
   extern Memc<Key> keysInUse;
} // namespace Keys
/******************************************************************************/
namespace Keys
{
   void Init();
   void SetDefaults();
   void Clear();
   void ResetToDefault();
   void SaveToFile();
   void ReadFromFile();
   void UpdateKeysInUse();
   Key FindKey(const Str& inTag);
   KB_KEY KeyFromName(const Str& inName);
   bool InUse(const Key& inKey);
   bool Down(const Key& k);
   bool Press(const Key& k);
   bool Double(const Key& k);
} // namespace Keys
bool MsAny();
int MsB();
/******************************************************************************/
