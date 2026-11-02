#ifndef __DEFINE_ITEMKIND
#define __DEFINE_ITEMKIND

// IK_2 is the semantic classification of tabs, IK_3 is used for item creation

////////////////////////////////////////////////////////////////////////////
// 1st classification 
//////////////////////////////////////////////////////////////////////////
#define IK1_NONE					0	// Null value
#define IK1_WEAPON					1	// Item<-
#define IK1_ARMOR					2	// Item<-
#define IK1_GENERAL					3	// Item<-
#define IK1_RIDE					4	// Item<-
#define IK1_SYSTEM					5	// <-
#define IK1_CHARGED					6	// Determine whether it is a commercial item.
#define IK1_HOUSING					7	// Housing

#define IK1_EFFECT					8	// Effect activates after creating a buff

#define IK1_ACTIVE					9	// Effect activates without creating a buff
#define IK1_PASSIVE					10	// Cannot be used directly; activates when placed in a UI slot
#define IK1_ACTIVEUI				11	// A UI window is called when the item is used

#define IK1_GOLD					12	// Money<-

////////////////////////////////////////////////////////////////////////////
// 2nd classification 
//////////////////////////////////////////////////////////////////////////
#define IK2_NONE                   0 // Null value
#define IK2_WEAPON_HAND            1 // Short range<-
#define IK2_WEAPON_DIRECT          2 // Short range<-
#define IK2_WEAPON_MAGIC           3 // Magic<-
#define IK2_ARMOR                  7 // Armor (suit, shield)<-
#define IK2_ARMORETC               8 // Peripheral armor (gauntlets, etc.)<-
#define IK2_CLOTH                  9 // Outfit (ordinary outfits)<-
#define IK2_CLOTHETC              10 // Peripheral outfit (gauntlets, etc.)<-
#define IK2_REFRESHER             11 // Perfume type<-
#define IK2_POTION                12 // Water bottle type<-
#define IK2_JEWELRY               13 // Accessory<-
#define IK2_FOOD                  14 // Food<-
#define IK2_MAGIC                 15 // Magic goods<-
#define IK2_GEM                   16 // Jewel<-
#define IK2_MATERIAL              17 // Crafting material<-
#define IK2_TOOLS                 18 // Tool<-
#define IK2_SYSTEM                19 // Used for the system<-
#define IK2_RIDING                20 // Small flying vehicle<-
#define IK2_MOB                   21 // <-Items used on monsters
#define IK2_BLINKWING             22 //<-
#define IK2_AIRFUEL               23 // Flying vehicle fuels<-
#define IK2_CHARM                 24 // Poster
#define IK2_BULLET                25 // Projectile
#define IK2_TEXT                  26 // Document
#define IK2_GMTEXT				  27 // GM command
#define IK2_GENERAL				  28 // Not a general's item... this is just used when there is nothing to classify -_-;;;;
#define	IK2_BUFF					29	// Buff item
#define	IK2_WARP				30
#define IK2_SKILL				31
#define IK2_CLOTHWIG			32	// Hair outfit (wig)
#define	IK2_BUFF2		33	// Buff item - expiry time
#define IK2_FURNITURE		34	// Housing - furniture
#define IK2_PAPERING		35	// Housing - wallpapering
#define	IK2_TOCASH		36	// Funny Coin
#define	IK2_BUFF_TOGIFT		37	// Item granted after the buff ends
#define	IK2_GUILDHOUSE_FURNITURE		38 //Guild house furniture
#define	IK2_GUILDHOUSE_NPC		39 //Guild house NPC
#define IK2_GUILDHOUSE_PAPERING 40 //Guild house wallpapering
#define	IK2_GUILDHOUES_COMEBACK	41 //Guild house return scroll

#define IK2_KEEP					42	// IK1_EFFECT - remove buff on time expiry
#define IK2_ONCE					43	// IK1_EFFECT - remove buff on use

#define	IK2_TELEPORTMAP				44	// Teleport map item
#define	IK2_BARUNA					45	// Baruna related item

#define	IK2_DECREASE				46	// Ability (option) decrease item
#define	IK2_RANDOMOPTION			47	// Ability (option) random grant item
#define	IK2_RESET					48	// Ability (option) reset item
#define	IK2_COLOSSEUM				49	// Colosseum item

#define	IK2_ENCHANT					50	// Refining related item
#define	IK2_INCREASE				51	// Ability (option) increase item
#define	IK2_UPGRADE					52	// Item upgrade function
#define	IK2_MAPOPEN					53	// Map opening item
#define	IK2_COSTUMESYSTEM			54	// Costume system item

#define	IK2_TREASURE				55	// Treasure chest system item
#define	IK2_TWOWEAPONMERGE			56	//Two-handed weapon synthesis item
#define	IK2_LEVELDOWNSCROLL			57	//Level down scroll
#define	IK2_ELLDINPOTION			58	//Eldin Jar related item

#define IK2_GOLD					59 // Money<-

#define IK2_COUNT					60 //Absolution Scroll buff count

////////////////////////////////////////////////////////////////////////////
// 3rd classification 
//////////////////////////////////////////////////////////////////////////
#define IK3_NONE                   0 //<- Null value
// Related to weapons (belongs to IK_WEAPON)
#define IK3_HAND                   1 //<-
#define IK3_SWD                    2 //<-
#define IK3_AXE                    3 //<-
#define IK3_CHEERSTICK             4 // <-
#define IK3_KNUCKLEHAMMER          5 //<-
#define IK3_WAND                   6 //<-
#define IK3_STAFF                  7 //<-
#define IK3_THSWD                  8 // Two-handed Sword
#define IK3_THAXE                  9 // Two-handed Axe
#define IK3_VIRTUAL               10 //<-Virtual items used by monsters
#define IK3_YOYO                  11 //Yoyo
#define IK3_BOW                   12 //Bow
#define IK3_YOBO				  13 //Use yoyo and bow at the same time
#define IK3_CROSSBOW              14 //Crossbow

// Related to armor (belongs to IK_ARMOR)
#define IK3_SHIELD                16 // Shield<-
#define IK3_HELMET                17 // Head protection armor<-
#define IK3_SUIT                  18 // Upper body (one-piece) protection armor<-
#define IK3_GAUNTLET              19 // Hand protection armor<-
#define IK3_BOOTS                 20 // Foot protection armor<-

// Related to outfits (belongs to IK2_CLOTH)
#define IK3_HAT                   21 // Hat outfit<-
#define IK3_MASK                  22 // Shoe outfit<-
#define IK3_SHOES                 23 // Shoe outfit<-
#define IK3_CLOAK                 24 // Cloak outfit<-
#define IK3_CLOTH                 57 // Clothes
#define IK3_GLOVE                 58 // Gloves

// General items
#define IK3_REFRESHER             25 // Mental power recovery<-
#define IK3_POTION                26 // Various water bottles<-
#define IK3_EARRING               27 // Earring<-
#define IK3_NECKLACE              28 // Necklace<-
#define IK3_RING                  29 // Ring<-
#define IK3_INSTANT               30 // Food made to be eaten instantly<-
#define IK3_COOKING               31 // Cooked food (food)<-
#define IK3_ICECEARM              32 // Made ice cream 2<-
#define IK3_PILL                  59 // Nutritional supplement pill
#define IK3_MAGICTRICK            33 // Various magic supplies<-
#define IK3_GEM                   34 // Plain jewel<-
#define IK3_DRINK                 35 // Vitalizer<-
#define IK3_COLLECTER		      36 // Collector<-
#define IK3_ELECARD		          37 // Attribute card<-
#define IK3_DICE		          38 // Power dice<-
#define IK3_SUPSTONE		      39 // Auxiliary stone<-
 
// Mount
#define IK3_BOARD                 40 // Board-type mount (hands usable)<-
#define IK3_STICK                 41 // Ridden type (hands unusable)<-
#define IK3_EVENTMAIN             42 // <-Event item: auto-granted, cannot be sold, traded, or picked up on a timer
#define IK3_QUEST                 43 // Quest item<-
#define IK3_MAP                   44 // Quest item<-
#define IK3_BLINKWING             45 // Quest item<-
#define IK3_EVENTSUB              46 // <-Event item: auto-granted, same as general items
#define IK3_TOWNBLINKWING         47 // <-Blinkwing that only returns to the village

//Europe New Car
#define IK3_CAR					86		// Car


//Flying vehicle item 2
#define IK3_ACCEL		         48 // Acceleration fuel item<-
#define IK3_DELETE		         49 // <-If dwItemkind3 is set to this, it is deleted automatically when the character loads.

//Commercial item
#define IK3_SCROLL		        50 //<-
#define IK3_ENCHANTWEAPON		51
#define IK3_CFLIGHT		        52
#define IK3_BFLIGHT		        53
#define IK3_MAGICBOTH			54
#define IK3_BCHARM		        55
#define IK3_RCHARM		        56 
#define IK3_ARROW		        60


//Socket card and piercing dice
#define IK3_PIERDICE			61
#define IK3_SOCKETCARD			62
#define IK3_SOCKETCARD2			63

//Document classification
#define IK3_TEXT_BOOK          	70 // Document
#define IK3_TEXT_SCROLL	       	71 // Document
#define IK3_TEXT_LETTER        	72 // Document

//Operator command as an item
#define	IK3_TEXT_UNDYING		80
#define	IK3_TEXT_DISGUISE		81
#define IK3_TEXT_INVISIBLE		82
#define IK3_TEXT_GM				83

// BINDS
#define	IK3_BINDS				84

// Monster summon
#define IK3_CREATE_MONSTER		85



#define IK3_POTION_BUFF_STR		90		// Buff potion
#define IK3_POTION_BUFF_DEX		91		// Buff potion
#define IK3_POTION_BUFF_INT		92		// Buff potion
#define IK3_POTION_BUFF_STA		93		// Buff potion
#define IK3_POTION_BUFF_DEFENSE	94		// Buff potion

#define IK3_ANGEL_BUFF					95		// Angel buff

// PET
#define IK3_PET							100		// Pet summon items
#define IK3_RANDOM_SCROLL		101		// Random scroll

#define IK3_ULTIMATE			102		// Ultimate weapon jewel

#define	IK3_LINK				104
// General
#define IK3_GENERAL			118		// General, with no classification.

#define IK3_ENCHANT			119

#define IK3_EGG					120		// Growth pet
#define	IK3_FEED				121

#define	IK3_TICKET					122		// Admission ticket
#define	IK3_POCKET					123		// Pouch

#define IK3_BED							124		// Housing - furniture - bed
#define IK3_SOFA							125		// Housing - furniture - sofa
#define IK3_WARDROBE				126		// Housing - furniture - wardrobe
#define IK3_CLOSET						127		// Housing - furniture - dressing table
#define IK3_TABLE						128		// Housing - furniture - table
#define IK3_CABINET					129		// Housing - furniture - display cabinet
#define IK3_PROPS						130		// Housing - furniture - prop
#define IK3_WALLPAPER				131		// Housing - wallpapering - wallpaper
#define IK3_CARPET						132		// Housing - wallpapering - flooring
#define	IK3_COUPLE_BUFF			133		// Couple effect
#define	IK3_FUNNYCOIN				134		// Funny Coin
#define	IK3_FLOWER					135		// Item to prevent overlap. The same kind cannot be used
#define IK3_BALLOON					136		// Balloon
#define IK3_WING							137		// Wings

#define IK3_VIS							138		// Vis
#define	IK3_TS_BUFF					139

#define IK3_TELEPORTER				140 //Guild house teleporter
#define IK3_REST							141	//Aura of rest
#define	IK3_DESK						142	// Housing - furniture - desk
#define	IK3_CHAIR						143	// Housing - furniture - chair
#define	IK3_CASE						144	// Housing - furniture - bookshelf
#define	IK3_BATH						145	// Housing - furniture - bathtub
#define	IK3_DRAWER					146	// Housing - furniture - side table

#define	IK3_CRYSTAL					147
#define IK3_KEY							148
#define IK3_CROSSARROW 			149

#define IK3_MAGICBARUNA 			150
#define IK3_ZEMBARUNA 				151
#define IK3_SHILDBARUNA 			152

//#define IK3_ENCHANTPET		153				//
#define IK3_SUMMON_NPC							153			//NPC summon item

//3rd Baruna refining related item
#define IK3_OPERCID					154 // Offer Seed
#define IK3_OPER							155 // Offer
#define IK3_CID							156 // Seed
#define IK3_OPERCRYSTAL			157 // Offer Crystal
#define IK3_CIDCRYSTAL				158 // Seed Crystal
#define IK3_OPERMIX					159 // Offer Fusion Agent
#define IK3_CIDMIX						160 // Seed Fusion Agent
#define IK3_MEAL							161 // Barium Powder
#define IK3_EXTRACT					162 // Extraction tool
//Commercial classification
#define IK3_BARUNA		        163 //Baruna August 19 addition, Yu Chi-hun


#define IK3_EXP_RATE						164	// Increase EXP gained
#define IK3_GENERAL_ENCHANT_RATE			165 // Increase normal refining chance
#define IK3_GEN_ATT_ENCHANT_RATE			166 // Increase normal & attribute refining chance
#define IK3_GENERAL_WEAPON_ENCHANT_RATE		167 // Increase normal weapon refining chance
#define IK3_ULTIMATE_UPGRADE_RATE			168 // Increase ultimate weapon upgrade chance
#define IK3_RESET_BIND						169 // Remove bound attribute
#define IK3_BARUNA_PROTECTION				170 // Protect the Baruna item when refining Baruna
#define IK3_BARUNA_PROTECTION_KEEP			171 // Protect the Baruna item and prevent refining value decrease when refining Baruna


#define IK3_BARUNAWEA_PIERCE_RUNE				172 // Ancient rune stone required for Baruna piercing
#define IK3_BARUNAAMO_PIERCE_RUNE				173 // Ancient rune stone required for Baruna piercing
#define IK3_BARUNA_PROTECTION_RUNE			174 // Prevent ancient rune stone destruction when piercing Baruna
#define IK3_BARUNA_PIERCE_RATE				175 // Increase chance when piercing Baruna

#define IK3_COLOSSEUM_BOSS_RATE				176 // Increase Colosseum true boss appearance chance
#define IK3_COLOSSEUM_RETRY					177 // Colosseum retry possible

//Costume synthesis destruction prevention item
#define IK3_COSTUME_DEFENDER					178 // Colosseum retry possible

//Two types of torches for the paid map system (area/dungeon)
#define IK3_MAPOPEN_AREA					179 // Colosseum retry possible
#define IK3_MAPOPEN_DUNGEON					180 // Colosseum retry possible


#define	IK3_TELEPORTMAP_BASIC				181	// Teleport map normal type
#define	IK3_TELEPORTMAP_USER				182	// Teleport map user-registered type

#define IK3_GENERAL_RANDOMOPTION_GEN		183	// Normal Awakening Scroll
#define IK3_GENERAL_RANDOMOPTION_INIT		184	// Normal Awakening Cancel Scroll
#define IK3_GENERAL_RANDOMOPTION_SAFE		185	// Normal Awakening Protection Scroll

#define IK3_SYSTEMPET_RANDOMOPTION_GEN		186	// Rear Pet Awakening Scroll
#define IK3_SYSTEMPET_RANDOMOPTION_INIT		187	// Rear Pet Awakening Cancel Scroll

#define IK3_COSTUME_RANDOMOPTION_GEN		188	// Blessing of the Goddess

#define IK3_EATPET_RANDOMOPTION_GEN			189	// Pickup Pet Awakening Scroll

#define IK3_DECREASE_EQUIP_LEVEL			190	// Item equip level decrease

#define IK3_BARUNA_RANDOMOPTION_INIT		191	// Baruna Awakening Cancel Scroll

#define IK3_BARUNA_ELE_PROPTECTION			192 // Baruna's Grace
#define IK3_BARUNA_ELE_PROPTECTION_KEEP		193	// Blessed Baruna's Grace
#define IK3_BARUNA_ELE_PROP_INCREASE		194	// Element vitalizer
#define IK3_ELEORB							195	// Attribute Orb

#define IK3_EQUIP_LEVEL							196	// Equipment level
#define IK3_GENERAL_GEN							197	// Normal Awakening Scroll
#define IK3_GENERAL_INIT						198	// Normal awakening cancel
#define IK3_COSTUME_GEN							199	// Blessing of the Goddess
#define IK3_EATPET_GEN							200	// Pickup Pet awakening scroll
#define IK3_SYSTEMPET_GEN						201	// Rear Pet awakening scroll
#define IK3_SYSTEMPET_INIT						202	// Rear Pet awakening cancel
#define IK3_SMELT_PROTECTION					203	// Refining protection
#define IK3_SMELT_PROTECTION_KEEP				204	// Item protection and prevention of refining value decrease
#define IK3_WEA_PIERCE_RUNE						205	// Weapon-only piercing rune stone
#define IK3_AMO_PIERCE_RUNE						206	// Armor-only piercing rune stone
#define IK3_PIERCE_PROTECTION					207	// Piercing protection item
#define IK3_PIERCE_RATE							208	// Piercing chance item
#define IK3_BOSS_RATE							209	// Boss chance increase
#define IK3_RETRY								210	// Retry
#define IK3_DUNGEON								211	// Paid map (for dungeons)

#define IK3_BOX								212	// Treasure chest system chest
#define IK3_BOXOPEN							213	// Treasure chest system key

#define IK3_SERVERMOVE							214	// Character server transfer

#define IK3_TRADEREGISTERITEM							215	// Craftsman's Contract // cash item for trade brokerage

#define IK3_SAVEPOTION							216	// HP recovery jar item
#define IK3_ELLDINKEY							217	// HP recovery jar unpacking item
#define IK3_FOODELLDIN							218	// HP recovery jar-only potion

#define IK3_LOOKRESTOREITEM							219	// Item appearance restoration scroll

#define IK3_NOMALLEVELDOWN							220	// Normal grade level down scroll
#define IK3_MASTERLEVELDOWN							221	// Master grade level down scroll
#define IK3_HEROLEVELDOWN							222	// Hero grade level down scroll

#define	IK3_TWOWEAPONMERGE_PROTECTION				223	// Two-handed weapon synthesis cash item (protection)

#define	IK3_SMELT_ULTIMATE_MATERIAL				224 // Ultimate enhancement material (Shining Orichalcum)
#define	IK3_SMELT_GENERAL_MATERIAL				225	// Normal enhancement material (Orichalcum)
#define	IK3_SMELT_ACCESSORY_MATERIAL			226 // Accessory enhancement material (Moonstone)


#define IK3_GOLD                   227 //<- Money
#define	IK3_USESKILL			228//Skill activation item (see magic setting columns EF~EO of ItemData/Spec_Item.txt)
#define IK3_MOREGETITEMSCROLL		229	//Acquisition Scroll

#define IK3_DUNCOOLRESET		230	//Shade's Hourglass

#define	IK3_MADRIGALBLESS		231	//Blessing of Madrigal
#define	IK3_RANDOMOPTION_RETRY	232	//Awakening Reroll Scroll

#define	IK3_PARTYSPEEDLEVELUP	233	//Troupe Growth Scroll
#define	IK3_PARTYPOINTFREE	234	//Troupe Points Unlimited Scroll

#define	IK3_PKPENALTYSCROLL_A	235	//Absolution Scroll
#define	IK3_PKPENALTYSCROLL_B	236	//Atonement Scroll
#define	IK3_PKPENALTYSCROLL_C	237	//Exemption Scroll

#define	IK3_ARMOREFFECTCHANGE	238	//Armor effect change item

#define	IK3_BUBBLEPOINT			239	//Item for displaying the bubble point buff

#define IK3_STAT_DICE			240	// Stat dice

#define IK3_PATLOOT_OPTION		241

#ifdef DAILY_QUEST
#define IK3_DAILY_QUEST			242
#endif // DAILY_QUEST

#define	IK3_SMELT_COSTUME_MATERIAL			243 // Costume enhancement material (Lightning Stone)
#define IK3_LIGHTNINGSTONE_MATERIAL			244	// Lightning Stone material
#define IK3_COSTUME_GEN_MAT_CANCEL				245	// Costume jewel cancel scroll
#define IK3_COSTUME_GEN_MAT					246	// Costume jewel

#define IK3_BARUNA_ENCHANT_RATE			247 // Increase Baruna refining chance

#define	IK3_SOCKETCARD3					248	// Baruna suit piercing card

#define IK3_BARUNA_GEN_PIC_MAT_CANCEL				249	// Costume jewel cancel scroll
#define IK3_BARUNA_GEN_PIC_MAT_CANCEL2				250	// Baruna weapon piercing scroll

#define IK3_REGION_BUFF					251		// Dungeon buff
#define IK3_REGION_DEBUFF					252		// Dungeon debuff

#define	IK3_POCKET2					253		// Advanced Pouch

#define MAX_ITEM_KIND3			254		// Total count of ItemKind3


#define MAX_UNIQUE_SIZE				400

// Control object Kind
#define CK1_CHEST				0    // <- Treasure chest
#define CK1_DOOR				1    // <- Door
#define CK1_TRIGGER				2    // Action object
#define CK1_HOUSING				3    // Housing furniture control
#define	CK1_GUILD_HOUSE				4    // Guild furniture control

#define CK2_FADE				1    // Disappearing control
#define CK2_KEEP				2    // Non-disappearing control

#define CK3_FULL				1    // Full animation
#define CK3_HALF				2    // 1/2 animation


//--------------------------- Grade start----------------------------------//
#define PET_VIS					1	// VisPet\

#define WEAPON_GENERAL			0	// Normal weapon
#define WEAPON_UNIQUE			1	// Unique weapon
#define WEAPON_ULTIMATE			2	// Ultimate weapon

#define ARMOR_SET				3	// Set armor

#define BARUNA_D			4	// Barunah weapon grade D
#define BARUNA_C			5	// Barunah weapon grade C
#define BARUNA_B			6	// Barunah weapon grade B
#define BARUNA_A			7	// Barunah weapon grade A
#define BARUNA_S			8	// Barunah weapon grade S

#define BARUNA_ULTIMATE		9	// Barunah ultimate weapon

//--------------------------- Grade end----------------------------------//




#endif