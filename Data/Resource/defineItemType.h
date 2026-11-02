//--------------------------- Item Type 1--------------------------------//

#define	TYPE1_NONE				0

#define	TYPE1_WEAPON				1
#define	TYPE1_ARMOR				2
#define	TYPE1_ACCESSORY			3
#define	TYPE1_MATERIAL			4
#define	TYPE1_CONSUME			5
#define	TYPE1_ALLEXCEPTION		6
#define	TYPE1_COSTUME			7
#define	TYPE1_POTION			8
#define	TYPE1_TWOWEAPONMERGE	9		//Two-Handed Weapon Synthesis Cash Item (Equipment Protection)

//Additional classification work to do before the 19th
#define	TYPE1_PET				10		//Pet Types

#define	TYPE1_SMELT				11		//Normal refine
#define	TYPE1_SMELT_ACCESSORY	12		//Accessory Refining
#define	TYPE1_SMELT_ELEMENT		13		//Attribute Refining
#define	TYPE1_BARUNASMELT		14		//Baruna Refining
#define	TYPE1_ULTIMATE			15		//Ultimate Conversion
#define	TYPE1_BARUNAELE			16		//Baruna Attribute Refining
#define	TYPE1_AWAKE				17		//Item Awakening
#define	TYPE1_PIERCING			18		//Piercing (Card)
#define	TYPE1_PIERCING_BARUNA	19		//Piercing (Baruna)
#define	TYPE1_USABLE			20		//Usable Items
#define	TYPE1_RIDE				21		//Flying Vehicle
#define	TYPE1_BOX				22		//Boxes
#define	TYPE1_FURNITURE			23		//Furniture Types
#define	TYPE1_SCROLL			24		//Scroll
#define	TYPE1_ETC				25		//Miscellaneous Types
#define	TYPE1_TELEPORTSCROLL	26		//Teleport Scroll
#define	TYPE1_LEVELDOWNSCROLL	27		//Level Down Scroll











//--------------------------- Item Type 2--------------------------------//
//------------------------------------------------------------------------//





#define TYPE2_NONE				0

#define	TYPE2_WEAPON_ONESWORD			1
#define	TYPE2_WEAPON_TWOSWORD			2
#define	TYPE2_WEAPON_ONEAXE			3
#define	TYPE2_WEAPON_TWOAXE			4
#define	TYPE2_WEAPON_KNUCKLE			5
#define	TYPE2_WEAPON_STICK			6
#define	TYPE2_WEAPON_BOW			7
#define	TYPE2_WEAPON_STAFF			8
#define	TYPE2_WEAPON_YOYO			9
#define	TYPE2_WEAPON_WAND			10

#define	TYPE2_WEAPON_ALLEXCEPTION		13

#define	TYPE2_ARMOR_FORCEZEM			11
#define	TYPE2_ARMOR_MAGICBOOK			12
#define	TYPE2_ARMOR_HELMET			14
#define	TYPE2_ARMOR_SUIT			15
#define	TYPE2_ARMOR_GUNTLET			16
#define	TYPE2_ARMOR_BOOTS			17
#define	TYPE2_ARMOR_SHIELD			18

#define	TYPE2_ACCESSORY_RING			19
#define	TYPE2_ACCESSORY_EARRING			20
#define	TYPE2_ACCESSORY_NECKLACE		21

#define	TYPE2_MATERIAL_EXCEPTION		22

#define	TYPE2_CONSUME_POTION			23
#define	TYPE2_CONSUME_SCROLL			24
#define	TYPE2_CONSUME_POSTER			25
#define	TYPE2_CONSUME_EXCEPTION			26


#define TYPE2_ALLEXCEPTION_ALLEXCEPTION		27

#define	TYPE2_COSTUME_MASK			28
#define	TYPE2_COSTUME_CLOAK			29
#define	TYPE2_COSTUME_HAT			30
#define	TYPE2_COSTUME_CLOTH			31
#define	TYPE2_COSTUME_GLOVE			32
#define	TYPE2_COSTUME_SHOES			33
#define	TYPE2_POTION_SAVE			34
#define	TYPE2_MATERIAL_ELLDIN			35
#define	TYPE2_CONSUME_ELLDIN			36
#define	TYPE2_TWOWEAPONMERGE_PROPTECTION	37		//Two-Handed Weapon Synthesis Cash Item (Equipment Protection)

//Additional classification work to do before the 19th

#define	TYPE2_PET_EGG				38		//Egg
#define	TYPE2_PET_REAR				39		//Rear Pet (Eating Pet)
#define	TYPE2_PET_PICKUP			40		//Pickup Pet
#define	TYPE2_PET_BUFF				41		//Buff Pet
#define	TYPE2_PET_SMELTSPRIT		42		//Refining Spirit


#define	TYPE2_SMELT_MATERIAL								43		//	Material
#define	TYPE2_SMELT_CASH_PROTECTION							44		//	Cash (Protection)
#define	TYPE2_SMELT_CASH_INCREASEPROP						45		//	Cash (Probability Increase)
#define	TYPE2_SMELT_ACCESSORY_MATERIAL						46		//	Material
#define	TYPE2_SMELT_ACCESSORY_CASH_PROPTECTION				47		//	Cash (Protection)
#define	TYPE2_SMELT_ELEMENT_CARD							48		//	Material
#define	TYPE2_SMELT_ELEMENT_CASH_PROPTECTION				49		//	Cash (Protection)

#define	TYPE2_BARUNASMELT_CID								50		//	Material
#define	TYPE2_BARUNASMELT_CIDCRYSTAL						51		//	Material
#define	TYPE2_BARUNASMELT_CIDMIX							52		//	Material
#define	TYPE2_BARUNASMELT_OPER								53		//	Material
#define	TYPE2_BARUNASMELT_OPERMIX							54		//	Material
#define	TYPE2_BARUNASMELT_OPERCID							55		//	Material
#define	TYPE2_BARUNASMELT_OPERCRYSTAL						56		//	Material
#define	TYPE2_BARUNASMELT_CASH_PROTECTION					57		//	Cash (Protection)
#define	TYPE2_BARUNASMELT_CASH_INCREASEPROP					58		//	Cash (Probability Increase)

#define	TYPE2_ULTIMATE_MATERIAL								59		//	Material
#define	TYPE2_ULTIMATE_CASH									60		//	Cash (Protection)
#define	TYPE2_ULTIMATE_CASH_INCREASEPROP					61		//	Cash (Probability Increase)

#define	TYPE2_BARUNAELE_ORB									62		//	Material
#define	TYPE2_BARUNAELE_CASH_PROPTECTION					63		//	Cash (Protection)

#define	TYPE2_BARUNA_CASH_INCREASEPROP						64		//	Cash (Probability Increase)
#define	TYPE2_AWAKE_SCROLL									65		//	Scroll of Awakening
#define	TYPE2_AWAKE_CANCEL									66		//	Cash (Cancellation)
#define	TYPE2_AWAKE_PROTECTION								67		//	Cash (Protection)
#define	TYPE2_AWAKE_BARUNA_CANCEL							68		//	Cash (Cancellation)
#define	TYPE2_AWAKE_PET_REAR								69		// Rear Pet Awakening Scroll
#define	TYPE2_AWAKE_PET_PICKUP								70		// Pickup Pet Awakening Scroll
#define	TYPE2_AWAKE_COSTUME									71		//	Costume Awakening (Blessing of the Goddess)

#define	TYPE2_PIERCING_SOCKETCARD							72		//	Material
#define	TYPE2_PIERCING_BARUNA_RUNE_WEAPON					73		//	Material
#define	TYPE2_PIERCING_BARUNA_RUNE_ARMOR					74		//	Baruna Rune (Armor)
#define	TYPE2_PIERCING_BARUNA_PROPTECTION					75		//	Cash (Protection)

#define	TYPE2_USABLE_INSTANTPOTION							76		//	Single-Use Potion
#define	TYPE2_USABLE_INSTANTFOOD							77		//	Single-Use Food
#define	TYPE2_USABLE_BUFFPOTION								78		//	Buff Potion
#define	TYPE2_USABLE_BUFFFOOD								79		//	Buff Food

#define	TYPE2_RIDE_BROOM									80		//	Broom
#define	TYPE2_RIDE_BOARD									81		//	Board
#define	TYPE2_RIDE_CAR										82		//	Car
#define	TYPE2_RIDE_WING										83		//	Wings

#define	TYPE2_BOX_RANDOM									84		//	Random Box
#define	TYPE2_BOX_PACKAGE									85		//	Package Box
#define	TYPE2_BOX_TREASURE									86		//	Treasure Chest
#define	TYPE2_BOX_TREASURE_KEY								87		//	Treasure Chest Key

#define	TYPE2_FURNITURE_BED									88		//	Bed
#define	TYPE2_FURNITURE_SOFA								89		//	Sofa
#define	TYPE2_FURNITURE_WARDROBE							90		//	Wardrobe
#define	TYPE2_FURNITURE_CLOSET								91		//	Dresser
#define	TYPE2_FURNITURE_TABLE								92		//	Small Table
#define	TYPE2_FURNITURE_CABINET								93		//	Display Cabinet
#define	TYPE2_FURNITURE_PROPS								94		//	Prop
#define	TYPE2_FURNITURE_WALLPAPER							95		//	Wallpaper
#define	TYPE2_FURNITURE_CARPET								96		//	Flooring
#define	TYPE2_FURNITURE_DESK								97		//	Desk
#define	TYPE2_FURNITURE_BATH								98		//	Bathtub
#define	TYPE2_FURNITURE_DRAWER								99		//	Side Table
#define	TYPE2_FURNITURE_CHAIR								100		//	Chair
#define	TYPE2_FURNITURE_GUILD_BED							101		//	Guild Bed
#define	TYPE2_FURNITURE_GUILD_SOFA							102		//	Guild Sofa
#define	TYPE2_FURNITURE_GUILD_WARDROBE						103		//	Guild Wardrobe
#define	TYPE2_FURNITURE_GUILD_CLOSET						104		//	Guild Dresser
#define	TYPE2_FURNITURE_GUILD_TABLE							105		//	Guild Table
#define	TYPE2_FURNITURE_GUILD_CABINET						106		//	Guild Display Cabinet
#define	TYPE2_FURNITURE_GUILD_PROPS							107		//	Guild Prop
#define	TYPE2_FURNITURE_GUILD_WALLPAPER						108		//	Guild Wallpaper
#define	TYPE2_FURNITURE_GUILD_CARPET						109		//	Guild Flooring
#define	TYPE2_FURNITURE_GUILD_DESK							110		//	Guild Desk
#define	TYPE2_FURNITURE_GUILD_BATH							111		//	Guild Bathtub
#define	TYPE2_FURNITURE_GUILD_DRAWER						112		//	Guild Side Table
#define	TYPE2_FURNITURE_GUILD_TELEPORTER					113		//	Guild Teleport
#define	TYPE2_FURNITURE_GUILD_CHAIR							114		//	Guild Chair
#define	TYPE2_FURNITURE_GUILD_CASE							115		//	Guild Bookshelf

#define	TYPE2_SCROLL_EXPRATE								116		//	EXP Scroll
#define	TYPE2_SCROLL_COLOSSEUMBOSSRATE						117		//	Boss Rate Increase
#define	TYPE2_SCROLL_COLOSSEUMRETRY							118		//	Retry

#define	TYPE2_ETC_BALLOON									119		//	Balloon
#define	TYPE2_ETC_ARROW										120		//	Arrow
#define	TYPE2_ETC_BOLT										121		//	Bolt
#define	TYPE2_ETC_MAGICTRICK								122		//	Toy
#define	TYPE2_ETC_VIS										123		//	Vis
#define	TYPE2_ETC_TROPHY									124		//	Spoils
#define	TYPE2_ETC_COLLECTER									125		//	Gathering Related
#define	TYPE2_ETC_ACCEL										126		//	Acceleful
#define	TYPE2_ETC_BLINKWING									127		//	Blinkwing
#define	TYPE2_ETC_ANGEL										128		//	Angel
#define	TYPE2_ETC_QUEST										129		//	Quest
#define	TYPE2_ETC_MIX										130		//	Material
#define	TYPE2_ETC_PETFOOD									131		//	Rear Pet Food
#define	TYPE2_ETC_PENYA										132		//	Penya
#define	TYPE2_TELEPORTSCROLL_NORMAL							133		//	Normal Teleport
#define	TYPE2_TELEPORTSCROLL_PREMIUM						134		//	Advanced Teleport

#define	TYPE2_LEVELDOWNSCROLL_NORMAL		135		//Level Down Scroll Normal
#define	TYPE2_LEVELDOWNSCROLL_MASTER	136		//Level Down Scroll Master
#define	TYPE2_LEVELDOWNSCROLL_HERO		137		//Level Down Scroll Hero