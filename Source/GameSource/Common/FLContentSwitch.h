
//date : 20101026
//author : gmpbigsun
//note : Handles enabling the features of various contents.

//Every content must specify its available versions and Default state -> SetupAllContent
//Setup for the development version is done in SetupUserContent_DEV.
//Setup for the release version is done per update number in SetupUserContent.
//The content type is on the very last line. Add it there

#pragma  once

enum ContentType;

typedef std::map< DWORD, DWORD >			CSContainer;
typedef CSContainer::iterator		CSIter;

enum ContentState
{
	//Uses the lower bits; supports up to 16 versions.
	CS_ERROR = 0,
	CS_NOT_SUPPORTED = 0x0001,		//Unavailable
	CS_VER1 = 0x0002,
	CS_VER2 = 0x0004,
	CS_VER3 = 0x0008,

	CS_VER_USERMAX = CS_VER3,
	CS_VER_MAX = 0xF000,
};

struct FLContentData
{
#ifdef __INTERNALSERVER
	friend class FLContentSwitch;
#endif

private:
	CSContainer m_cBaseData;
	CSContainer m_cUserData;

	BOOL IsValidUserKey( ContentType eType );
	BOOL SetupAllUserState( ContentState eState );

public:
	size_t GetSize_UserContent( ) { return m_cUserData.size(); }
	size_t GetSize_BaseContent( ) { return m_cBaseData.size(); }

	//Registers all possible Versions of all content.
	BOOL RegisterBaseContent( ContentType eType, DWORD dwBitComposion, ContentState eDefaultType );

	//Registers the Version currently in use, such as the update number.
	BOOL RegisterUserContent( ContentType eType, ContentState eState );
	
	//Gets the content state of the user currently in use.
	DWORD GetUserContent( ContentType eType );

	//Gets the Default state of that content.
	DWORD GetDefaultContentState( ContentType eType );

	//Checks that UserContent has no errors based on BaseContent.
	BOOL CheckUserContent( );

	//reset
	void Reset( );

	//Inserts types missing from UserContent in the Default state.
	int InsertMissedUserContent( ); 
};

class  FLContentSwitch
{
public:
	static FLContentSwitch* GetSingletonPtr( );
	DWORD GetContentState( ContentType eType ) { return m_kContent.GetUserContent( eType ); }

#ifdef __INTERNALSERVER
	void SetContentState( ContentType eType, ContentState eState ) { m_kContent.m_cUserData[ eType ] = eState; }
#endif

private:
	FLContentSwitch( ) { Init(); }
	~FLContentSwitch( ) { }
	BOOL Init( );
	void SetupAllContent( );		//Register all content
	void SetupUserContent_DEV( );   // for DEV
	void SetupUserContent( const int nUserVer );		// for release

	FLContentData m_kContent;
};

typedef FLContentSwitch CS;

_inline FLContentSwitch* GetCS() { return CS::GetSingletonPtr(); }
_inline DWORD _GetContentState( ContentType eType ) { return GetCS()->GetContentState( eType ); }

//Content type
enum ContentType
{
	CT_OPTION_17						//VER1, VER2 : 17th update option save feature added
	, CT_SHOP_CART_17					//VER1, VER2 : 17th update shopping cart feature
	, CT_CANCELLATION					//VER1 : 17th update binding release
	, CT_NEW_INVENTORY					//VER1, VER2 : 17th update inventory expansion
	, CT_COLOSSEUM						//VER1 : 17th update Colosseum
	, CT_LOADSEQ_IMAGEDATA				//VER1 : read resfile later, VER2 : read resfile first
	, CT_ITEM_CHARGE					//VER1 : 17th update item monetization\t
	, CT_BARUNA_PEARCING				//VER1 : 17th update Varuna piercing
	, CT_COSTUME_MIX					//VER1 : 17th update costume synthesis
	, CT_DONATION						//VER1 : 17th update cooperative donation
	, CT_BLIND_WNDMAP					//VER1 : full map and minimap monetization applied
	, CT_TELEPORTER						//VER1 : 17th update teleport
	, CT_NEW_ENCHANTEFFECT				//VER1 : old refining effect, VER2 : new refining effect
	, CT_RENDER_QUESTEMOTICON			//VER1 : no display, VER2 : icons by quest type, full map display
	, CT_EVENT_ARENA					//VER1: 18th update event arena
	, CT_INFO_NOTICE					//VER1, VER2: changed notice announcement method
	, CT_TICKETITEM						//VER1 : 18th update paid map entry item
	, CT_DROP_ITEM_REFORM				//VER1 : 18th update item drop improvement
	, CT_TREASURE_CHEST					//VER1 : treasure chest item
	, CT_CONSIGNMENT_MARKET				//VER1 : brokerage exchange
	, CT_SERVER_MOVEMENT				//VER1 : character world transfer
	, CT_ELLDINS_JAR					//VER1 : Eldin's Jar ( potion storage )
	, CT_MADRIGAL_GIFT					//VER1 : Madrigal's Gift
	, CT_SHUTDOWN_RULE					//VER1 : shutdown system
	, CT_COMPOSE_TWOWEAPON19			//VER1 : two-handed weapon synthesis
	, CT_NEWUI_19						//VER1, VER2 : full UI overhaul
	, CT_LOOKS_CHANGE					//VER1 : item appearance change
	, CT_DB_ITEM_EXTEND					//VER1 : DB item-related table expansion
	, CT_ATTR_SYSTEM_MODIFY				//VER1 : element refining correction value fix
	, CT_REAWAKENING					//VER1 : awakening reroll
	, CT_FLYFF_PIECE_SYSTEM				//VER1 : Flyff piece system
	

	, CT_MAX
};





