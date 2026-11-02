//이 파일 수정 시에 절대 EditPlus를 사용하시지 마십시요.
//유니코드 부분에 충돌이 있습니다.
//메모장을 사용하여 주십시요.

/*
국가별 NPC 출력 설정 방법
SetLang( 국가 디파인 )
SetLang( 국가 디파인, 국가 서브 디파인 )
SetOutput( truth )g

setLang으로 국가 설정. SetOutput으로 설정된 국가에만 NPC를 출력 할지(ture), 출력 안할지(false) 설정.
기본값은 truth임
*/

/*
국가별 MMI 출력 설정 방법
AddMenuLang( LANG_KOR, MMI_XXXX )
가운데 0은 SUB LANG 
여러국가에서 나와야 하는경우엔 여러개 써야함 

AddVendorSlotLang

	설명	: AddVendorSlot( 0, IDS_CHARACTER_INC_000022 );의 확장입니다.
	사용법	: AddVendorSlotLang( LANG_JAP, 0, IDS_CHARACTER_INC_000022 );
	// 뒤 2개 인자는 AddVendorSlot과 동일 하고 앞의 두개는
	// 국가 디파인, 국가 서브 디파인입니다.

AddVendorItemLang
	// 위와 같은 형태의 확장입니다.


	국가 디파인, lang.h를 참조하시기 바랍니다
*/

/*
NPC에 세율(세금) 미적용 방법

사용법 : SetIgnorePurchaseTax() 
설명 : 해당 명령어를 스크립트에 추가하면 해당npc가 판매하는 아이템에 대한 세금이 부여되지 않는다. (단. 판매시는 적용)


*/


MaFl_Mikyel
{
	setting
	{
		AddMenu( MMI_DIALOG );
		m_nStructure= SRT_QUESTOFFICE;
            	//SetMusic( BGM_NPC_SOLEMN );
		SetImage
		(
		IDS_CHARACTER_INC_000000
		);
		m_szDialog= "MaFl_Mikyel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000001
	);
}

MaFl_Benku
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetMusic( BGM_NPC_SOLEMN2);
		SetImage
		(
		IDS_CHARACTER_INC_000002
		);
		m_szDialog= "MaFl_Benku.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000003
	);
}

MaFl_Macus
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000004
		);
		m_szDialog= "MaFl_Macus.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000005
	);
}

MaFl_Zaikun
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000006
		);
		m_szDialog= "MaFl_Zaikun.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000007
	);
}

MaFl_Roji
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000008
		);
		m_szDialog= "MaFl_Roji.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000009
	);
}

MaFl_Noier
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000010
		);
		m_szDialog= "MaFl_Noier.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000011
	);
}

MaFl_Herney
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000012
		);
		m_szDialog= "MaFl_Herney.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000013
	);
}

MaFl_Geron
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000014
		);
		m_szDialog= "MaFl_Geron.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000015
	);
}

MaFl_SgRadion
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000016
		);
		m_szDialog= "MaFl_SgRadion.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000017
	);
}

MaFl_Pheeby
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000018
		);
		m_szDialog= "MaFl_Pheeby.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000019
	);
}

MaFl_Boboku
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		//AddMenu( MMI_PIERCING_REMOVE );
		//AddMenu( MMI_CHANGEELEM );
		//AddMenu( MMI_QUEST );
		AddVendorItem( 0, IK3_SWD, 1, 15, 27, 50 );
		AddVendorItem( 0, IK3_AXE, 1, 15, 27, 50 );
		AddVendorItem( 1, IK3_CHEERSTICK, 3, 15, 27, 50 );
		AddVendorItem( 1, IK3_KNUCKLEHAMMER, 3, 15, 27, 50 );
		AddVendorItem( 2, IK3_BOW, 2, 15, 27, 50 );
		AddVendorItem( 2, IK3_YOYO, 2, 15, 27, 50 );
		//AddVendorItem( 3, IK3_PET, -1, 0, 100, 100);
		m_nStructure= SRT_WEAPON;
		SetImage
		(
		IDS_CHARACTER_INC_000020
		);
		m_szDialog= "MaFl_Boboku.txt";
		//	m_szDlgQuest = "MaFl_Boboku_q.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000021
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000022
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000023
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000024
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000025
	);
}

MaFl_Boboko
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SUIT, 1, 15, 27, 25 );
		AddVendorItem( 0, IK3_HELMET, 1, 15, 27, 25 );
		AddVendorItem( 0, IK3_GAUNTLET, 1, 15, 27, 25 );
		AddVendorItem( 0, IK3_BOOTS, 1, 15, 27, 25 );
		AddVendorItem( 1, IK3_SUIT, 3, 15, 27, 25 );
		AddVendorItem( 1, IK3_HELMET, 3, 15, 27, 25 );
		AddVendorItem( 1, IK3_GAUNTLET, 3, 15, 27, 25 );
		AddVendorItem( 1, IK3_BOOTS, 3, 15, 27, 25 );
		AddVendorItem( 2, IK3_SUIT, 2, 15, 27, 25 );
		AddVendorItem( 2, IK3_HELMET, 2, 15, 27, 25 );
		AddVendorItem( 2, IK3_GAUNTLET, 2, 15, 27, 25 );
		AddVendorItem( 2, IK3_BOOTS, 2, 15, 27, 25 );
		m_nStructure= SRT_SHIELD;
		SetImage
		(
		IDS_CHARACTER_INC_000026
		);
		m_szDialog= "MaFl_Boboko.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000027
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000028
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000029
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000030
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000031
	);
}

MaFl_Luda
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SWD, 0, 1, 14, 50 );
		AddVendorItem( 0, IK3_AXE, 0, 1, 14, 50 );
		AddVendorItem( 1, IK3_SUIT, 0, 1, 14, 25 );
		AddVendorItem( 1, IK3_HELMET, 0, 1, 14, 25 );
		AddVendorItem( 1, IK3_GAUNTLET, 0, 1, 14, 25 );
		AddVendorItem( 1, IK3_BOOTS, 0, 1, 14, 25 );
		AddVendorItem( 2, IK3_SHIELD, -1, 1, 28, 100 );
		m_nStructure= SRT_BUCKLER;
		SetImage
		(
		IDS_CHARACTER_INC_000032
		);
		m_szDialog= "MaFl_Luda.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000033
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000034
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000035
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000036
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000037
	);
}

MaFl_Lui
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 0, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 1, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 1, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_ARROW, -1, 5, 5, 50 );
		m_nStructure= SRT_GENERAL;
		SetImage
		(
		IDS_CHARACTER_INC_000038
		);
		m_szDialog= "MaFl_Lui.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000039
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000041
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000042
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000043
	);
}

MaFl_Losha
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
//		AddMenuLang( LANG_JAP, MMI_CHANGTICKET01 );
		//AddMenu( MMI_QUEST );
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
//		AddVendorItemLang( LANG_TWN, 1, IK3_EVENTSUB, -1, 200, 200, 50 );
//		AddVendorItemLang( LANG_JAP, 1, IK3_EVENTSUB, -1, 200, 200, 99 );
		m_nStructure= SRT_FOOD;
		SetImage
		(
		IDS_CHARACTER_INC_000044
		);
		m_szDialog= "MaFl_Losha.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000045
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000046
	);
//	 AddVendorSlotLang( LANG_TWN, 1, IDS_CHARACTER_INC_000047 );
//	 AddVendorSlotLang( LANG_JAP, 1, IDS_CHARACTER_INC_000047 );

}

MaFl_Marche
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_WAND, 4, 15, 27, 100 );
		AddVendorItem( 1, IK3_STAFF, 4, 15, 27, 100 );
		AddVendorItem( 2, IK3_BLINKWING, -1, 1, 2, 50 );
		AddVendorItem( 2, IK3_TOWNBLINKWING, -1, 1, 2, 50 );
		AddVendorItem( 3, IK3_SUIT, 4, 15, 27, 25 );
		AddVendorItem( 3, IK3_HELMET, 4, 15, 27, 25 );
		AddVendorItem( 3, IK3_GAUNTLET, 4, 15, 27, 25 );
		AddVendorItem( 3, IK3_BOOTS, 4, 15, 27, 25 );
		m_nStructure= SRT_MAGIC;
		SetImage
		(
		IDS_CHARACTER_INC_000050
		);
		m_szDialog= "MaFl_Marche.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000051
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000052
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000053
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000054
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000055
	);
}

MaFl_Juria
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_RANK_GUILD ); // 길드랭킹1
		AddMenu( MMI_RANK_WAR ); // 길드랭킹2
		AddMenu( MMI_RANK_INFO ); // 길드랭킹3
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );
		m_nStructure= SRT_PUBLICOFFICE;
		SetImage
		(
		IDS_CHARACTER_INC_000056
		);
		m_szDialog= "MaFl_Juria.txt";
	}
	SetName
	(
	IDS_CHARACTER_INC_000057
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);
}

MaFl_Dior
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_STICK, -1, 1, 30, 100 );
		AddVendorItem( 1, IK3_BOARD, -1, 1, 30, 100 );
		AddVendorItem( 2, IK3_ACCEL, -1, 1, 1, 100 );
		m_nStructure= SRT_STATION;
		SetImage
		(
		IDS_CHARACTER_INC_000058
		);
		m_szDialog= "MaFl_Dior.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000059
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000060
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000061
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000062
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000063
	);
}

MaFl_Is
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_MASK, -1, 1, 2, 100 );
		SetImage
		(
		IDS_CHARACTER_INC_000064
		);
		m_szDialog= "MaFl_Is.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000065
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000066
	);
}

MaFl_HairShop
{
	setting
	{
		SetOutput( false );

		AddMenu( MMI_BEAUTYSHOP );
		SetImage
		(
		IDS_CHARACTER_INC_000067
		);
	}

	SetName
	(
	IDS_CHARACTER_INC_000068
	);
}

MaFl_FaceOff
{
	setting
	{
		AddMenu( MMI_BEAUTYSHOP_SKIN );
        AddMenu( MMI_BEAUTYSHOP );
		AddMenu(MMI_LOOKCHANGE);          
		
		SetImage
		(
		IDS_CHARACTER_INC_000628
		);
	}

	SetName
	(
	IDS_CHARACTER_INC_000629
	);
}

MaFl_Ispim
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000069
		);
		m_szDialog= "MaFl_Ispim.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000070
	);
}

MaFl_Isruel
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_HAT, -1, 1, 2, 100 );
		SetImage
		(
		IDS_CHARACTER_INC_000071
		);
		m_szDialog= "MaFl_Isruel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000072
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000073
	);
}

MaFl_Ismeralda
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000074
		);
		m_szDialog= "MaFl_Ismeralda.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000075
	);
}

MaFl_Mule
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000076
		);
		m_szDialog= "MaFl_Mule.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000077
	);
}

MaFl_Valin
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000078
		);
		m_szDialog= "MaFl_Valin.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000079
	);
}

MaFl_Rooney
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000080
		);
		m_szDialog= "MaFl_Rooney.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000081
	);
}

MaFl_LodeLight
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_MARKING );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000082
		);
		m_szDialog= "MaFl_LodeLight.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000083
	);
}

MaFL_Paul
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000084
		);
		m_szDialog= "MaFl_Paul.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000085
	);
}

MaFl_Dunkan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000086
		);
		m_szDialog= "MaFl_Dunkan.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000087
	);
}

MaFl_Stin
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000088
		);
		m_szDialog= "MaFl_Stin.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000089
	);
}

MaFl_Jeff
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000090
		);
		m_szDialog= "MaFl_Jeff.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000091
	);
}

MaFl_Tommy
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000092
		);
		m_szDialog= "MaFl_Tommy.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000093
	);
}

MaFl_Masa
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000094
		);
		m_szDialog= "MaFl_Masa.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000095
	);
}

MaFl_Demian
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000096
		);
		m_szDialog= "MaFl_Demian.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000097
	);
}

MaFl_Tucani
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000098
		);
		m_szDialog= "MaFl_Tucani.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000099
	);
}

MaFl_Radyon
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000100
		);
		m_szDialog= "MaFl_Radyon.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000101
	);
}

MaFl_Kimel
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000102
		);
		m_szDialog= "MaFl_Kimel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000103
	);
}

MaFl_Leily
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000104
		);
		m_szDialog= "MaFl_Leily.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000105
	);
}



MaSa_Molang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000106
		);
		m_szDialog= "MaSa_Molang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000107
	);
}

MaSa_Neidan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000108
		);
		m_szDialog= "MaSa_Neidan.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000109
	);
}

MaSa_Brodeay
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000110
		);
		m_szDialog= "MaSa_Brodeay.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000111
	);
}

MaSa_Troupemember1
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000112
		);
		m_szDialog= "MaSa_Troupemember1.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000113
	);
}

MaSa_Troupemember2
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000114
		);
		m_szDialog= "MaSa_Troupemember2.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000115
	);
}

MaSa_Troupemember3
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000116
		);
		m_szDialog= "MaSa_Troupemember3.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000117
	);
}

MaSa_Troupemember4
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000118
		);
		m_szDialog= "MaSa_Troupemember4.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000119
	);
}

MaSa_Troupemember5
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000120
		);
		m_szDialog= "MaSa_Troupemember5.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000121
	);
}

MaSa_Kheymerhan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000122
		);
		m_szDialog= "MaSa_Kheymerhan.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000123
	);
}

MaSa_Lancomi
{
	setting
	{
		AddMenu( MMI_DIALOG );
		m_nStructure= SRT_QUESTOFFICE;
		SetImage
		(
		IDS_CHARACTER_INC_000124
		);
		m_szDialog= "MaSa_Lancomi.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000125
	);
}

MaSa_Helena
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_RANK_GUILD ); // 길드랭킹1
		AddMenu( MMI_RANK_WAR ); // 길드랭킹2
		AddMenu( MMI_RANK_INFO ); // 길드랭킹3
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );
		m_nStructure= SRT_PUBLICOFFICE;
		SetImage
		(
		IDS_CHARACTER_INC_000126
		);
		m_szDialog= "MaSa_Helena.txt";
	}
	SetName
	(
	IDS_CHARACTER_INC_000127
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);
}

MaSa_Martin
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		//AddMenu( MMI_CHRISTTREE  );
		SetEquip( II_ARM_M_CLO_SANTA01HAT, II_ARM_M_CLO_SANTA01SUIT, II_ARM_M_CLO_SANTA01GLOVES, II_ARM_M_CLO_SANTA01SHOES );
		AddVendorItem( 0, IK3_WAND, 4, 18, 54, 100 );
		AddVendorItem( 1, IK3_STAFF, 4, 18, 54, 100 );
		AddVendorItem( 2, IK3_BLINKWING, -1, 1, 2, 50 );
		AddVendorItem( 2, IK3_TOWNBLINKWING, -1, 1, 2, 50 );
		AddVendorItem( 3, IK3_SUIT, 4, 18, 41, 25 );
		AddVendorItem( 3, IK3_HELMET, 4, 18, 41, 25 );
		AddVendorItem( 3, IK3_GAUNTLET, 4, 18, 41, 25 );
		AddVendorItem( 3, IK3_BOOTS, 4, 18, 41, 25 );
		m_nStructure= SRT_MAGIC;
		SetImage
		(
		IDS_CHARACTER_INC_000128
		);
		m_szDialog= "MaSa_Martin.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000129
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000130
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000131
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000132
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000133
	);
}

MaSa_Bill
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 0, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 1, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 1, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_ARROW, -1, 5, 5, 50 );
		AddVendorItem( 3, IK3_PILL, -1, 1, 2, 50 );
		m_nStructure= SRT_GENERAL;
		SetImage
		(
		IDS_CHARACTER_INC_000134
		);
		m_szDialog= "MaSa_Bill.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000135
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000137
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000138
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000139
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000136
	);
}

MaSa_Tina
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_STICK, -1, 1, 30, 100 );
		AddVendorItem( 1, IK3_BOARD, -1, 1, 30, 100 );
		AddVendorItem( 2, IK3_ACCEL, -1, 1, 1, 100 );
		m_nStructure= SRT_STATION;
		SetImage
		(
		IDS_CHARACTER_INC_000140
		);
		m_szDialog= "MaSa_Tina.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000141
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000142
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000143
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000144
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000145
	);
}

MaSa_Bulrox
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddMenu( MMI_PIERCING );
		//AddMenu( MMI_PIERCING_REMOVE );
		//AddMenu( MMI_CHANGEELEM );
		AddVendorItem( 0, IK3_SWD, 1, 18, 54, 50 );
		AddVendorItem( 0, IK3_AXE, 1, 18, 54, 50 );
		AddVendorItem( 1, IK3_CHEERSTICK, 3, 18, 54, 50 );
		AddVendorItem( 1, IK3_KNUCKLEHAMMER, 3, 18, 54, 50 );
		AddVendorItem( 2, IK3_BOW, 2, 18, 54, 50 );
		AddVendorItem( 2, IK3_YOYO, 2, 18, 54, 50 );
		m_nStructure= SRT_WEAPON;
		SetImage
		(
		IDS_CHARACTER_INC_000146
		);
		m_szDialog= "MaSa_Bulrox.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000147
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000148
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000149
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000150
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000151
	);
}

MaSa_Bozman
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		//AddMenu( MMI_CHRISTWORK  );
		SetEquip( II_ARM_M_CLO_SANTA01HAT, II_ARM_M_CLO_SANTA01SUIT, II_ARM_M_CLO_SANTA01GLOVES, II_ARM_M_CLO_SANTA01SHOES );
		AddVendorItem( 0, IK3_SUIT, 1, 18, 41, 25 );
		AddVendorItem( 0, IK3_HELMET, 1, 18, 41, 25 );
		AddVendorItem( 0, IK3_GAUNTLET, 1, 18, 41, 25 );
		AddVendorItem( 0, IK3_BOOTS, 1, 18, 41, 25 );
		AddVendorItem( 1, IK3_SUIT, 3, 18, 41, 25 );
		AddVendorItem( 1, IK3_HELMET, 3, 18, 41, 25 );
		AddVendorItem( 1, IK3_GAUNTLET, 3, 18, 41, 25 );
		AddVendorItem( 1, IK3_BOOTS, 3, 18, 41, 25 );
		AddVendorItem( 2, IK3_SUIT, 2, 18, 41, 25 );
		AddVendorItem( 2, IK3_HELMET, 2, 18, 41, 25 );
		AddVendorItem( 2, IK3_GAUNTLET, 2, 18, 41, 25 );
		AddVendorItem( 2, IK3_BOOTS, 2, 18, 41, 25 );
		m_nStructure= SRT_SHIELD;
		SetImage
		(
		IDS_CHARACTER_INC_000152
		);
		m_szDialog= "MaSa_Bozman.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000153
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000154
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000155
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000156
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000157
	);
}

MaSa_Colack
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SHIELD, -1, 18, 54, 100 );
		//AddVendorItem( 1, IK3_PET, -1, 0, 100, 100);
		m_nStructure= SRT_BUCKLER;
		SetImage
		(
		IDS_CHARACTER_INC_000158
		);
		m_szDialog= "MaSa_Colack.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000159
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000160
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000161
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000162
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000163
	);
}

MaSa_Karin
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		m_nStructure= SRT_FOOD;
		SetImage
		(
		IDS_CHARACTER_INC_000164
		);
		m_szDialog= "MaSa_Karin.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000165
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000166
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000167
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000168
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000169
	);
}

MaSa_Leann
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_MASK, -1, 1, 3, 40);
		AddVendorItem( 0, IK3_HAT, -1, 1, 2, 30 );
		AddVendorItem( 0, IK3_SHOES, -1, 1, 1, 30 );
		SetImage
		(
		IDS_CHARACTER_INC_000170
		);
		m_szDialog= "MaSa_Leann.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000171
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000172
	);
}

MaSa_Ann
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000173
		);
		m_szDialog= "MaSa_Ann.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000174
	);
}

MaSa_Herth
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000175
		);
		m_szDialog= "MaSa_Herth.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000176
	);
}

MaSa_Janne
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000177
		);
		m_szDialog= "MaSa_Janne.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000178
	);
}

MaSa_Kimberley
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000179
		);
		m_szDialog= "MaSa_Kimberley.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000180
	);
}

MaSa_Masa
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000181
		);
		m_szDialog= "MaSa_Masa.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000182
	);
}

MaSa_Maki
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000183
		);
		m_szDialog= "MaSa_Maki.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000184
	);
}

MaSa_LodeLight
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_MARKING );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000185
		);
		m_szDialog= "MaSa_LodeLight.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000186
	);
}

MaFl_IspimEve1
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000187
		);
		m_szDialog= "MaFl_IspimEve1.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000188
	);
}

MaDa_Adin
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000189
		);
		m_szDialog= "MaDa_Adin.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000190
	);
}

MaDa_Kerhi
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000191
		);
		m_szDialog= "MaDa_Kerhi.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000192
	);
}

MaDa_PstVenken
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000193
		);
		m_szDialog= "MaDa_PstVenken.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000194
	);
}

MaDa_PstLuellui
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000195
		);
		m_szDialog= "MaDa_PstLuellui.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000196
	);
}

MaDa_PstDien
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000197
		);
		m_szDialog= "MaDa_PstDien.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000198
	);
}

MaMa_Ancimys
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000199
		);
		m_szDialog= "MaMa_Ancimys.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000200
	);
}

MaDa_ClrTubearto
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000201
		);
		m_szDialog= "MaDa_ClrTubearto.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000202
	);
}

MaDa_ClrFebeitoe
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000203
		);
		m_szDialog= "MaDa_ClrFebeitoe.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000204
	);
}

MaDa_ClrShyrilepe
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000205
		);
		m_szDialog= "MaDa_ClrShyrilepe.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000206
	);
}

MaDa_ClrRuenpharel
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000207
		);
		m_szDialog= "MaDa_ClrRuenpharel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000208
	);
}

MaDa_ClrPasteil
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000209
		);
		m_szDialog= "MaDa_ClrPasteil.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000210
	);
}

MaDa_ClrHondurel
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000211
		);
		m_szDialog= "MaDa_ClrHondurel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000212
	);
}

MaDa_Guardian01
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000213
		);
		m_szDialog= "MaDa_Guardian01.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000214
	);
}

MaDa_Guardian02
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000215
		);
		m_szDialog= "MaDa_Guardian02.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000216
	);
}

MaDa_Guardian03
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000217
		);
		m_szDialog= "MaDa_Guardian03.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000218
	);
}

MaDa_Guardian04
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000219
		);
		m_szDialog= "MaDa_Guardian04.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000220
	);
}

MaDa_Guardian05
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000221
		);
		m_szDialog= "MaDa_Guardian05.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000222
	);
}

MaDa_Guardian06
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000223
		);
		m_szDialog= "MaDa_Guardian06.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000224
	);
}

MaDa_Lurif
{
	setting
	{
		AddMenu( MMI_DIALOG );
		m_nStructure= SRT_QUESTOFFICE;
		SetImage
		(
		IDS_CHARACTER_INC_000225
		);
		m_szDialog= "MaDa_Lurif.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000226
	);
}

MaDa_LodeLight
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_MARKING );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000227
		);
		m_szDialog= "MaDa_LodeLight.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000228
	);
}

MaDa_Stima
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE );
		AddVendorItem( 0, IK3_SWD, 1, 55, 60, 50 );
		AddVendorItem( 0, IK3_AXE, 1, 55, 60, 50 );
		AddVendorItem( 1, IK3_CHEERSTICK, 3, 55, 60, 50 );
		AddVendorItem( 1, IK3_KNUCKLEHAMMER, 3, 55, 60, 50 );
		AddVendorItem( 2, IK3_BOW, 2, 55, 60, 50 );
		AddVendorItem( 2, IK3_YOYO, 2, 55, 60, 50 );
		AddVendorItem( 3, IK3_WAND, 4, 55, 60, 50 );
		AddVendorItem( 3, IK3_STAFF, 4, 55, 60, 50 );
		m_nStructure= SRT_WEAPON;
		SetImage
		(
		IDS_CHARACTER_INC_000229
		);
		m_szDialog= "MaDa_Stima.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000230
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000231
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000232
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000233
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000234
	);
}

MaDa_Phacham
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE );
		AddVendorItem( 0, IK3_SUIT, 1, 42, 60, 25 );
		AddVendorItem( 0, IK3_HELMET, 1, 42, 60, 25 );
		AddVendorItem( 0, IK3_GAUNTLET, 1, 42, 60, 25 );
		AddVendorItem( 0, IK3_BOOTS, 1, 42, 60, 25 );
		AddVendorItem( 1, IK3_SUIT, 3, 42, 60, 25 );
		AddVendorItem( 1, IK3_HELMET, 3, 42, 60, 25 );
		AddVendorItem( 1, IK3_GAUNTLET, 3, 42, 60, 25 );
		AddVendorItem( 1, IK3_BOOTS, 3, 42, 60, 25 );
		AddVendorItem( 2, IK3_SUIT, 2, 42, 60, 25 );
		AddVendorItem( 2, IK3_HELMET, 2, 42, 60, 25 );
		AddVendorItem( 2, IK3_GAUNTLET, 2, 42, 60, 25 );
		AddVendorItem( 2, IK3_BOOTS, 2, 42, 60, 25 );
		AddVendorItem( 3, IK3_SUIT, 4, 42, 60, 25 );
		AddVendorItem( 3, IK3_HELMET, 4, 42, 60, 25 );
		AddVendorItem( 3, IK3_GAUNTLET, 4, 42, 60, 25 );
		AddVendorItem( 3, IK3_BOOTS, 4, 42, 60, 25 );
		m_nStructure= SRT_SHIELD;
		SetImage
		(
		IDS_CHARACTER_INC_000235
		);
		m_szDialog= "MaDa_Phacham.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000236
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000237
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000238
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000239
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000240
	);
}

MaDa_DwarpetRedy
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000241
		);
		m_szDialog= "MaDa_DwarpetRedy.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000242
	);
}

MaDa_DwarpetRedyJunior
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000243
		);
		m_szDialog= "MaDa_DwarpetRedyJunior.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000244
	);
}

MaDa_DwarpetDodo
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000245
		);
		m_szDialog= "MaDa_DwarpetDodo.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000246
	);
}

MaDa_DwarpetKenny
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000247
		);
		m_szDialog= "MaDa_DwarpetKenny.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000248
	);
}

MaDa_DwarpetJodan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000249
		);
		m_szDialog= "MaDa_DwarpetJodan.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000250
	);
}

MaDa_DwarpetDig
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000251
		);
		m_szDialog= "MaDa_DwarpetDig.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000252
	);
}

MaDa_DwarpetFlick
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000253
		);
		m_szDialog= "MaDa_DwarpetFlick.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000254
	);
}

MaDa_DwarpetMine
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000255
		);
		m_szDialog= "MaDa_DwarpetMine.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000256
	);
}

MaDa_DwarpetActo
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000257
		);
		m_szDialog= "MaDa_DwarpetActo.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000258
	);
}

MaDa_Achaben
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 0, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 1, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 1, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_ARROW, -1, 5, 5, 50 );
		AddVendorItem( 3, IK3_PILL, -1, 1, 3, 50 );
		m_nStructure= SRT_GENERAL;
		SetImage
		(
		IDS_CHARACTER_INC_000259
		);
		m_szDialog= "MaDa_Achaben.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000260
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000262
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000263
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000264
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000261
	);
}

MaDa_Almani
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_STICK, -1, 1, 30, 100 );
		AddVendorItem( 1, IK3_BOARD, -1, 1, 30, 100 );
		AddVendorItem( 2, IK3_ACCEL, -1, 1, 1, 100 );
		m_nStructure= SRT_STATION;
		SetImage
		(
		IDS_CHARACTER_INC_000265
		);
		m_szDialog= "MaDa_Almani.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000266
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000267
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000268
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000269
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000270
	);
}

MaDa_Bolpor
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		m_nStructure= SRT_FOOD;
		SetImage
		(
		IDS_CHARACTER_INC_000271
		);
		m_szDialog= "MaDa_Bolpor.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000272
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000273
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000274
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000275
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000276
	);
}

MaFl_Bolpor_Event
{
	setting
	{
		AddMenu( MMI_JP_11TH_ANNIVERSARY_PIGGY_EXCHANGE_2015 );
		
		SetOutput(false);
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	
		SetImage
		(
		IDS_CHARACTER_INC_000271
		);
	}

	SetName
	(
	IDS_CHARACTER_INC_001205
	);
}

MaDa_Chitller
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000277
		);
		m_szDialog= "MaDa_Chitller.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000278
	);
}

MaDa_Eshylop
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000279
		);
		m_szDialog= "MaDa_Eshylop.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000280
	);
}

MaDa_CloneEshylop
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000281
		);
		m_szDialog= "MaDa_CloneEshylop.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000282
	);
}

MaDa_Haven
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );

		AddVendorItem( 0, IK3_WAND, 12, 61, 80, 100 );
		AddVendorItem( 1, IK3_STAFF, 12, 61, 80, 100 );
		AddVendorItem( 3, IK3_SUIT, 12, 59, 100, 25 );
		AddVendorItem( 3, IK3_HELMET, 12, 59, 100, 25 );
		AddVendorItem( 3, IK3_GAUNTLET, 12, 59, 100, 25 );
		AddVendorItem( 3, IK3_BOOTS, 12, 59, 100, 25 );
		AddVendorItem( 0, IK3_WAND, 13, 61, 80, 100 );
		AddVendorItem( 1, IK3_STAFF, 13, 61, 80, 100 );
		AddVendorItem( 3, IK3_SUIT, 13, 59, 100, 25 );
		AddVendorItem( 3, IK3_HELMET, 13, 59, 100, 25 );
		AddVendorItem( 3, IK3_GAUNTLET, 13, 59, 100, 25 );
		AddVendorItem( 3, IK3_BOOTS, 13, 59, 100, 25 );
		AddVendorItem( 0, IK3_WAND, 4, 55, 100, 100 );
		AddVendorItem( 1, IK3_STAFF, 4, 55, 100, 100 );
		AddVendorItem( 2, IK3_BLINKWING, -1, 1, 2, 50 );
		AddVendorItem( 2, IK3_TOWNBLINKWING, -1, 1, 2, 50 );
		m_nStructure= SRT_MAGIC;
		SetImage
		(
		IDS_CHARACTER_INC_000283
		);
		m_szDialog= "MaDa_Haven.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000284
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000285
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000286
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000287
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000288
	);
}

MaDa_Ollien
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_RANK_GUILD ); // 길드랭킹1
		AddMenu( MMI_RANK_WAR ); // 길드랭킹2
		AddMenu( MMI_RANK_INFO ); // 길드랭킹3
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );
		m_nStructure= SRT_PUBLICOFFICE;
		SetImage
		(
		IDS_CHARACTER_INC_000289
		);
		m_szDialog= "MaDa_Ollien.txt";
	}
	SetName
	(
	IDS_CHARACTER_INC_000290
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);
}

MaDa_Roocky
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SUIT, 6, 59, 100, 25 );
		AddVendorItem( 0, IK3_HELMET, 6, 59, 100, 25 );
		AddVendorItem( 0, IK3_GAUNTLET, 6, 59, 100, 25 );
		AddVendorItem( 0, IK3_BOOTS, 6, 59, 100, 25 );
		AddVendorItem( 0, IK3_SUIT, 7, 59, 100, 25 );
		AddVendorItem( 0, IK3_HELMET, 7, 59, 100, 25 );
		AddVendorItem( 0, IK3_GAUNTLET, 7, 59, 100, 25 );
		AddVendorItem( 0, IK3_BOOTS, 7, 59, 100, 25 );
		AddVendorItem( 1, IK3_SUIT, 10, 59, 100, 25 );
		AddVendorItem( 1, IK3_HELMET, 10, 59, 100, 25 );
		AddVendorItem( 1, IK3_GAUNTLET, 10, 59, 100, 25 );
		AddVendorItem( 1, IK3_BOOTS, 10, 59, 100, 25 );
		AddVendorItem( 1, IK3_SUIT, 11, 59, 100, 25 );
		AddVendorItem( 1, IK3_HELMET, 11, 59, 100, 25 );
		AddVendorItem( 1, IK3_GAUNTLET, 11, 59, 100, 25 );
		AddVendorItem( 1, IK3_BOOTS, 11, 59, 100, 25 );
		AddVendorItem( 2, IK3_SUIT, 8, 59, 100, 25 );
		AddVendorItem( 2, IK3_HELMET, 8, 59, 100, 25 );
		AddVendorItem( 2, IK3_GAUNTLET, 8, 59, 100, 25 );
		AddVendorItem( 2, IK3_BOOTS, 8, 59, 100, 25 );
		AddVendorItem( 2, IK3_SUIT, 9, 59, 100, 25 );
		AddVendorItem( 2, IK3_HELMET, 9, 59, 100, 25 );
		AddVendorItem( 2, IK3_GAUNTLET, 9, 59, 100, 25 );
		AddVendorItem( 2, IK3_BOOTS, 9, 59, 100, 25 );
		m_nStructure= SRT_SHIELD;
		SetImage
		(
		IDS_CHARACTER_INC_000291
		);
		m_szDialog= "MaDa_Roocky.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000292
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000293
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000294
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000295
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000296
	);
}

MaDa_Remine
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddMenu( MMI_PIERCING );
		//AddMenu( MMI_PIERCING_REMOVE );
		//AddMenu( MMI_CHANGEELEM );
		AddVendorItem( 0, IK3_SWD, 1, 55, 80, 50 );
		AddVendorItem( 0, IK3_AXE, 1, 55, 80, 50 );
		AddVendorItem( 0, IK3_SWD, 6, 55, 80, 50 );
		AddVendorItem( 0, IK3_AXE , 6, 55, 80, 50 );
		AddVendorItem( 1, IK3_CHEERSTICK, 3, 55, 81, 50 );
		AddVendorItem( 1, IK3_KNUCKLEHAMMER, 3, 55, 81, 50 );
		AddVendorItem( 2, IK3_BOW, 2, 55, 80, 50 );
		AddVendorItem( 2, IK3_YOYO, 2, 55, 80, 50 );
		m_nStructure= SRT_WEAPON;
		SetImage
		(
		IDS_CHARACTER_INC_000297
		);
		m_szDialog= "MaDa_Remine.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000298
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000299
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000300
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000301
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000302
	);
}

MaDa_Krinton
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SHIELD, -1, 49, 80, 100 );
		m_nStructure= SRT_BUCKLER;
		SetImage
		(
		IDS_CHARACTER_INC_000303
		);
		m_szDialog= "MaDa_Krinton.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000304
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000305
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000306
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000307
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000308
	);
}

MaDa_DrEst
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_000309
		);
		m_szDialog= "MaDa_DrEst.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000310
	);
}

MaFl_DrEstly
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000311
		);
		m_szDialog= "MaFl_DrEstly.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000312
	);
}

MaFl_DrEstern
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000313
		);
		m_szDialog= "MaSa_DrEstern.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000314
	);
}

MaDa_LodeLight2
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_MARKING );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000315
		);
		m_szDialog= "MaDa_LodeLight2.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000316
	);
}

MaDa_Kablloc
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddMenu( MMI_PIERCING );
		//AddMenu( MMI_PIERCING_REMOVE );
		//AddMenu( MMI_CHANGEELEM );
		AddVendorItem( 0, IK3_SWD, 6, 60, 100, 25 );
		AddVendorItem( 0, IK3_AXE, 6, 60, 100, 25 );
		AddVendorItem( 0, IK3_SWD, 1, 80, 100, 25 );
		AddVendorItem( 0, IK3_AXE, 1, 80, 100, 25 );
		AddVendorItem( 1, IK3_CHEERSTICK, 3, 60, 100, 50 );
		AddVendorItem( 1, IK3_KNUCKLEHAMMER, 3, 60, 100, 50 );
		AddVendorItem( 2, IK3_WAND, 4, 60, 100, 50 );
		AddVendorItem( 2, IK3_STAFF, 4, 60, 100, 50 );
		AddVendorItem( 3, IK3_YOYO, 2, 60, 100, 50 );
		AddVendorItem( 3, IK3_BOW, 2, 60, 100, 50 );
		m_nStructure= SRT_WEAPON;
		SetImage
		(
		IDS_CHARACTER_INC_000317
		);
		m_szDialog= "MaDa_Kablloc.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000318
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000319
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000320
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000321
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000322
	);
}

MaDa_Chenbing
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SUIT, 6, 59, 100, 17 );
		AddVendorItem( 0, IK3_HELMET, 6, 59, 100, 17 );
		AddVendorItem( 0, IK3_GAUNTLET, 6, 59, 100, 17 );
		AddVendorItem( 0, IK3_BOOTS, 6, 59, 100, 17 );
		AddVendorItem( 0, IK3_SUIT, 7, 59, 100, 17 );
		AddVendorItem( 0, IK3_HELMET, 7, 59, 100, 17 );
		AddVendorItem( 0, IK3_GAUNTLET, 7, 59, 100, 17 );
		AddVendorItem( 0, IK3_BOOTS, 7, 59, 100, 17 );
		AddVendorItem( 1, IK3_SUIT, 10, 59, 100, 17 );
		AddVendorItem( 1, IK3_HELMET, 10, 59, 100, 17 );
		AddVendorItem( 1, IK3_GAUNTLET, 10, 59, 100, 17 );
		AddVendorItem( 1, IK3_BOOTS, 10, 59, 100, 17 );
		AddVendorItem( 1, IK3_SUIT, 11, 59, 100, 17 );
		AddVendorItem( 1, IK3_HELMET, 11, 59, 100, 17 );
		AddVendorItem( 1, IK3_GAUNTLET, 11, 59, 100, 17 );
		AddVendorItem( 1, IK3_BOOTS, 11, 59, 100, 17 );
		AddVendorItem( 2, IK3_SUIT, 12, 59, 100, 17 );
		AddVendorItem( 2, IK3_HELMET, 12, 59, 100, 17 );
		AddVendorItem( 2, IK3_GAUNTLET, 12, 59, 100, 17 );
		AddVendorItem( 2, IK3_BOOTS, 12, 59, 100, 17 );
		AddVendorItem( 2, IK3_SUIT, 13, 59, 100, 17 );
		AddVendorItem( 2, IK3_HELMET, 13, 59, 100, 17 );
		AddVendorItem( 2, IK3_GAUNTLET, 13, 59, 100, 17 );
		AddVendorItem( 2, IK3_BOOTS, 13, 59, 100, 17 );
		AddVendorItem( 3, IK3_SUIT, 8, 59, 100, 17 );
		AddVendorItem( 3, IK3_HELMET, 8, 59, 100, 17 );
		AddVendorItem( 3, IK3_GAUNTLET, 8, 59, 100, 17 );
		AddVendorItem( 3, IK3_BOOTS, 8, 59, 100, 17 );
		AddVendorItem( 3, IK3_SUIT, 9, 59, 100, 17 );
		AddVendorItem( 3, IK3_HELMET, 9, 59, 100, 17 );
		AddVendorItem( 3, IK3_GAUNTLET, 9, 59, 100, 17 );
		AddVendorItem( 3, IK3_BOOTS, 9, 59, 100, 17 );
		m_nStructure= SRT_SHIELD;
		SetImage
		(
		IDS_CHARACTER_INC_000323
		);
		m_szDialog= "MaDa_Chenbing.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000324
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000325
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000326
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000327
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000328
	);
}

MaDa_Jinitte
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		m_nStructure= SRT_FOOD;
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		SetImage
		(
		IDS_CHARACTER_INC_000329
		);
		m_szDialog= "MaDa_Jinitte.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000330
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000331
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000332
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000333
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000334
	);
}

MaDa_Tandy
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		m_nStructure= SRT_GENERAL;
//		AddVendorItem( 0, IK3_COLLECTER, -1, 15, 15, 100 );
		AddVendorItem( 0, IK3_BLINKWING, -1, 1, 10, 100 );
		AddVendorItem( 0, IK3_TOWNBLINKWING, -1, 1, 10, 100 );
		AddVendorItem( 1, IK3_BCHARM, -1, 20, 20, 25 );
		AddVendorItem( 1, IK3_RCHARM, -1, 20, 20, 25 );
		AddVendorItem( 1, IK3_ARROW, -1, 5, 5, 25 );
		AddVendorItem( 2, IK3_REFRESHER, -1, 1, 5, 25 );
		AddVendorItem( 2, IK3_DRINK, -1, 1, 5, 25 );
		AddVendorItem( 2, IK3_PILL, -1, 4, 4, 25 );
		SetImage
		(
		IDS_CHARACTER_INC_000335
		);
		m_szDialog= "MaDa_Tandy.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000336
	);

//	AddVendorSlot( 0,
//	IDS_CHARACTER_INC_000337
//	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000338
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000339
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000340
	);
}

MaDa_Hent
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000341
		);
		m_szDialog= "MaDa_Hent.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000342
	);
}

MaDa_Pyre
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000343
		);
		m_szDialog= "MaDa_Pyre.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000344
	);
}

MaDa_Tailer
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000345
		);
		m_szDialog= "MaDa_Tailer.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000346
	);
}

MaDa_Lorein
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_WEA_YOY_MISHEN, II_ARM_F_JST_HELMET04, II_ARM_F_JST_SUIT04, II_ARM_F_JST_GAUNTLET04, II_ARM_F_JST_BOOTS04 );
		SetFigure( MI_FEMALE, 1, 0xff0f000f, 1 );
		SetImage
		(
		IDS_CHARACTER_INC_000347
		);
		m_szDialog= "MaDa_Lorein.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000348
	);
}

MaDa_Homeit
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_RIN_SUIT06, II_ARM_F_RIN_GAUNTLET06, II_ARM_F_RIN_BOOTS06 );
		SetFigure( MI_FEMALE, 1, 0xff0000ff, 3 );
		SetImage
		(
		IDS_CHARACTER_INC_000349
		);
		m_szDialog= "MaDa_Homeit.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000350
	);
}

MaDa_Heingard
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000351
		);
		m_szDialog= "MaDa_Heingard.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000352
	);
}

MaDa_Eliff
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_WEA_BOW_REGEN, II_ARM_F_RAG_HELMET04, II_ARM_F_RAG_SUIT04, II_ARM_F_RAG_GAUNTLET04, II_ARM_F_RAG_BOOTS04 );
		SetFigure( MI_FEMALE, 1, 0xff0f000f, 1 );
		SetImage
		(
		IDS_CHARACTER_INC_000353
		);
		m_szDialog= "MaDa_Eliff.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000354
	);
}

MaDa_Liekyen
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000355
		);
		m_szDialog= "MaDa_Liekyen.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000356
	);
}

MaDa_Rupim
{
	setting
	{
	
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_RIN_SUIT06, II_ARM_F_RIN_GAUNTLET06, II_ARM_F_RIN_BOOTS06 );
		SetFigure( MI_FEMALE, 1, 0xff00ff, 2 );
		SetImage
		(
		IDS_CHARACTER_INC_000357
		);
		m_szDialog= "MaDa_Rupim.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000358
	);
}

MaDa_Kailreard
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000359
		);
		m_szDialog= "MaDa_Kailreard.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000360
	);
}

MaFl_Santa
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000361
		);
		m_szDialog= "MaFl_Santa.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000362
	);
}

MaFl_Prist
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000363
		);
		m_szDialog= "MaFl_Prist.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000364
	);
}

MaFl_Hans
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000365
		);
		m_szDialog= "MaFl_Hans.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000366
	);
}

Npc_Reward
{
	setting
	{
		AddMenu( MMI_INPUT_REWARD );
		AddMenu( MMI_SHOW_REWARD );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000367
		);
		m_szDialog= "";
	}

	SetName
	(
	IDS_CHARACTER_INC_000368
	);
}

MaFl_PuPang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000369
		);
		m_szDialog= "MaFl_PuPang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000370
	);
}

KePe_Shun
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		//AddMenu( MMI_CHANGEELEM );
		AddVendorItem( 0, IK3_SWD, 6, 15, 100, 25 );
		AddVendorItem( 0, IK3_AXE, 6, 15, 100, 25 );
		AddVendorItem( 0, IK3_SWD, 1, 15, 100, 25 );
		AddVendorItem( 0, IK3_AXE, 1, 15, 100, 25 );
		AddVendorItem( 1, IK3_CHEERSTICK, 3, 15, 100, 50 );
		AddVendorItem( 1, IK3_KNUCKLEHAMMER, 3, 15, 100, 50 );
		AddVendorItem( 2, IK3_BOW, 2, 15, 100, 50 );
		AddVendorItem( 2, IK3_YOYO, 2, 15, 100, 50 );
		m_nStructure= SRT_WEAPON;
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000371
		);
		m_szDialog= "KePe_Shun.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000372
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000373
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000374
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000375
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000376
	);
}

KePe_Rocbin
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SUIT, 1, 15, 100, 17 );
		AddVendorItem( 0, IK3_HELMET, 1, 15, 100, 17 );
		AddVendorItem( 0, IK3_GAUNTLET, 1, 15, 100, 17 );
		AddVendorItem( 0, IK3_BOOTS, 1, 15, 100, 17 );
		AddVendorItem( 0, IK3_SUIT, 6, 15, 100, 17 );
		AddVendorItem( 0, IK3_HELMET, 6, 15, 100, 17 );
		AddVendorItem( 0, IK3_GAUNTLET, 6, 15, 100, 17 );
		AddVendorItem( 0, IK3_BOOTS, 6, 15, 100, 17 );
		AddVendorItem( 0, IK3_SUIT, 7, 15, 100, 17 );
		AddVendorItem( 0, IK3_HELMET, 7, 15, 100, 17 );
		AddVendorItem( 0, IK3_GAUNTLET, 7, 15, 100, 17 );
		AddVendorItem( 0, IK3_BOOTS, 7, 15, 100, 17 );
		AddVendorItem( 1, IK3_SUIT, 3, 15, 100, 17 );
		AddVendorItem( 1, IK3_HELMET, 3, 15, 100, 17 );
		AddVendorItem( 1, IK3_GAUNTLET, 3, 15, 100, 17 );
		AddVendorItem( 1, IK3_BOOTS, 3, 15, 100, 17 );
		AddVendorItem( 1, IK3_SUIT, 10, 15, 100, 17 );
		AddVendorItem( 1, IK3_HELMET, 10, 15, 100, 17 );
		AddVendorItem( 1, IK3_GAUNTLET, 10, 15, 100, 17 );
		AddVendorItem( 1, IK3_BOOTS, 10, 15, 100, 17 );
		AddVendorItem( 1, IK3_SUIT, 11, 15, 100, 17 );
		AddVendorItem( 1, IK3_HELMET, 11, 15, 100, 17 );
		AddVendorItem( 1, IK3_GAUNTLET, 11, 15, 100, 17 );
		AddVendorItem( 1, IK3_BOOTS, 11, 15, 100, 17 );
		AddVendorItem( 2, IK3_SUIT, 2, 15, 100, 17 );
		AddVendorItem( 2, IK3_HELMET, 2, 15, 100, 17 );
		AddVendorItem( 2, IK3_GAUNTLET, 2, 15, 100, 17 );
		AddVendorItem( 2, IK3_BOOTS, 2, 15, 100, 17 );
		AddVendorItem( 2, IK3_SUIT, 8, 15, 100, 17 );
		AddVendorItem( 2, IK3_HELMET, 8, 15, 100, 17 );
		AddVendorItem( 2, IK3_GAUNTLET, 8, 15, 100, 17 );
		AddVendorItem( 2, IK3_BOOTS, 8, 15, 100, 17 );
		AddVendorItem( 2, IK3_SUIT, 9, 15, 100, 17 );
		AddVendorItem( 2, IK3_HELMET, 9, 15, 100, 17 );
		AddVendorItem( 2, IK3_GAUNTLET, 9, 15, 100, 17 );
		AddVendorItem( 2, IK3_BOOTS, 9, 15, 100, 17 );
		AddVendorItem( 3, IK3_SHIELD, -1, 1, 100, 100 );
		m_nStructure= SRT_SHIELD;
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000377
		);
		m_szDialog= "KePe_Rocbin.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000378
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000379
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000380
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000381
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000382
	);
}

KePe_Ciel
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_WAND, 4, 15, 80, 100 );
		AddVendorItem( 1, IK3_STAFF, 4, 15, 80, 100 );
		AddVendorItem( 2, IK3_BLINKWING, -1, 1, 2, 50 );
		AddVendorItem( 2, IK3_TOWNBLINKWING, -1, 1, 2, 50 );
		AddVendorItem( 2, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_PILL, -1, 4, 4, 50 );
		AddVendorItem( 3, IK3_SUIT, 4, 15, 80, 25 );
		AddVendorItem( 3, IK3_HELMET, 4, 15, 80, 25 );
		AddVendorItem( 3, IK3_GAUNTLET, 4, 15, 80, 25 );
		AddVendorItem( 3, IK3_BOOTS, 4, 15, 80, 25 );
		m_nStructure= SRT_MAGIC;
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000383
		);
		m_szDialog= "KePe_Ciel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000384
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000385
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000386
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000387
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000388
	);
}

KePe_Yuna
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		m_nStructure= SRT_GENERAL;
//		AddVendorItem( 0, IK3_COLLECTER, -1, 15, 15, 100 );
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		AddVendorItem( 1, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 1, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 2, IK3_ARROW, -1, 5, 5, 50 );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000389
		);
		m_szDialog= "KePe_Yuna.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000390
	);

//	AddVendorSlot( 0,
//	IDS_CHARACTER_INC_000391
//	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000392
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000393
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000394
	);
}

KePe_Heron
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000395
		);
		m_szDialog= "KePe_Heron.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000396
	);
}

MaDa_Cell
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000397
		);
		m_szDialog= "MaDa_Cell.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000398
	);
}

MaDa_Rankashu
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000399
		);
		m_szDialog= "MaDa_Rankashu.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000400
	);
}

DuDk_Drian
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000401
		);
		m_szDialog= "DuDk_Drian.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000402
	);
}

DuDk_CTRL
{
	setting
	{
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000403
		);
		m_szDialog= "";
	}

	SetName
	(
	IDS_CHARACTER_INC_000404
	);
}

DuDk_Nevil
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000405
		);
		m_szDialog= "DuDk_Nevil.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000406
	);
}

MaDa_Bernard
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000407
		);
		m_szDialog= "MaDa_Bernard.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000408
	);
}

DuDk_Kazen
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000409
		);
		m_szDialog= "DuDk_Kazen.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000410
	);
}

MaDa_Andre
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000411
		);
		m_szDialog= "MaDa_Andre.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000412
	);
}

MaDa_Nein
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000413
		);
		m_szDialog= "MaDa_Nein.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000414
	);
}

MaFl_Jeffo
{
	setting
	{
		SetEquip( II_ARM_F_CLO_KOREAN01HAT, II_ARM_F_CLO_KOREAN01SUIT, II_ARM_F_CLO_KOREAN01SHOES );
		SetFigure( MI_FEMALE, 0, 0xff0000ff, 0 );
		AddMenu( MMI_BANKING );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000415
		);
		m_szDialog= "MaFl_Juria.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000416
	);
}

MaFl_InstantBank
{
	setting
	{
		AddMenu( MMI_BANKING );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000417
		);
		m_szDialog= "";
	}

	SetName
	(
	IDS_CHARACTER_INC_000418
	);
}

Mada_Guildcombatshop // 길드대전 상인
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
                AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		AddVendorItem( 1, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 1, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 2, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_PILL, -1, 1, 3, 50 );
		AddVendorItem( 3, IK3_ARROW, -1, 5, 5, 50 );
		m_nStructure= SRT_GENERAL;
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000419
		);
		m_szDialog= "Mada_Guildcombatshop.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000420
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000421
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000422
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000423
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000424
	);
}

Mafl_Guildcombatshop // 일대일 길드대전 상인
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
                AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		AddVendorItem( 1, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 1, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 2, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_PILL, -1, 1, 3, 50 );
		AddVendorItem( 3, IK3_ARROW, -1, 5, 5, 50 );
		SetImage
		(
		IDS_CHARACTER_INC_000419
		);
		m_szDialog= "Mada_Guildcombatshop.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000420
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000421
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000422
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000423
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000424
	);
}

MaFl_Furan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_WINE_EVENT_FLARIS_2014 );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
		
		SetImage
		(
		IDS_CHARACTER_INC_000425
		);
		m_szDialog= "MaFl_Furan.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000426
	);
}

MaSa_Furan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_WINE_EVENT_SAINT_2014 );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
		
		SetImage
		(
		IDS_CHARACTER_INC_000427
		);
		m_szDialog= "MaSa_Furan.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000428
	);
}

MaDa_Furan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_WINE_EVENT_DARKON_2014 );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
		
		SetImage
		(
		IDS_CHARACTER_INC_000429
		);
		m_szDialog= "MaDa_Furan.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000430
	);
}

MaSa_Flraness
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000431
		);
		m_szDialog= "MaFl_Flraness.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000432
	);
}

MaFl_GuildWar
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GUILDWAR_APP );
		AddMenu( MMI_GUILDWAR_STATE );
		AddMenu( MMI_GUILDWAR_JOIN );
		AddMenu( MMI_GUILDCOMBAT_SELECTION );
		AddMenu( MMI_GUILDCOMBAT_INFO_BOARD1 );
		AddMenu( MMI_GUILDCOMBAT_INFO_BOARD2 );
		AddMenu( MMI_GUILDCOMBAT_INFO_BOARD3 );
		SetImage
		(
		IDS_CHARACTER_INC_000433
		);
		m_szDialog= "MaFl_GuildWarser.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000434
	);
}

MaFl_Donaris
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GUILDWAR_CANCEL );
		AddMenu( MMI_GUILDCOMBAT_RANKING );
		AddMenu( MMI_GUILDCOMBAT_JACKPOT );
		AddMenu( MMI_GUILDCOMBAT_JACKPOT2 );
		AddMenu( MMI_GUILDCOMBAT_INFO_TEX );

		SetImage
		(
		IDS_CHARACTER_INC_000435
		);
		m_szDialog= "MaFl_Donaris.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000436
	);
}

//크리스마스 이벤트
MaFl_Buruto
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000437
		);
		m_szDialog= "MaFl_Buruto.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000438
	);
}

MaFl_Aramy
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000439
		);
		m_szDialog= "MaFl_Aramy.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000440
	);
}

MaFl_Atto
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000441
		);
		m_szDialog= "MaFl_Atto.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000442
	);
}

//설 이벤트 NPC
MaFl_Juglin
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000443
		);
		m_szDialog= "MaFl_Juglin.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000444
	);
}

MaFl_Chorus1
{
	setting
	{
		SetEquip( II_ARM_F_CHR_KOREAN01HAT, II_ARM_F_CHR_KOREAN01SUIT, II_ARM_F_CHR_KOREAN01SHOES );
		SetFigure( MI_FEMALE, 0, 0xFFFFFFFF, 1 );	
	
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000445
		);
		m_szDialog= "MaFl_Chorus1.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000446
	);
}

MaFl_Chorus2
{
	setting
	{
		SetEquip( II_ARM_F_CHR_KOREAN01HAT, II_ARM_F_CHR_KOREAN01SUIT, II_ARM_F_CHR_KOREAN01SHOES );
		SetFigure( MI_FEMALE, 0, 0xFF00FFF0, 2 );
		
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000447
		);
		m_szDialog= "MaFl_Chorus2.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000448
	);
}

MaFl_Chorus3
{
	setting
	{
		SetEquip( II_ARM_F_CHR_KOREAN01HAT, II_ARM_F_CHR_KOREAN01SUIT, II_ARM_F_CHR_KOREAN01SHOES );
		SetFigure( MI_FEMALE, 0, 0xFFFF00FF, 1 );

		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000449
		);
		m_szDialog= "MaFl_Chorus3.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000450
	);
}

MaFl_Chorus4
{
	setting
	{
		SetEquip( II_ARM_F_CHR_KOREAN01HAT, II_ARM_F_CHR_KOREAN01SUIT, II_ARM_F_CHR_KOREAN01SHOES );
		SetFigure( MI_FEMALE, 0, 0xFF000F8F, 2 );

		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000451
		);
		m_szDialog= "MaFl_Chorus4.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000452
	);
}

MaDa_Hachal
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000453
		);
		m_szDialog= "MaDa_Hachal.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000454
	);
}

MaDa_CloneHachal
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000455
		);
		m_szDialog= "MaDa_Hachal.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000456
	);
}

MaDa_Laloa
{
	setting
	{
		
		SetEquip( II_ARM_F_MAG_HELMET08, II_ARM_F_MAG_SUIT08, II_ARM_F_MAG_GAUNTLET08, II_ARM_F_MAG_BOOTS08 );
		SetFigure( MI_FEMALE, 0, 0xff080808, 2 );
		
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_000457
		);
		m_szDialog= "MaDa_Laloa.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000458
	);
}


//보스 몬스터 캐릭터
MaFl_Himadel
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000459
		);
		m_szDialog= "MaFl_Himadel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000460
	);
}

MaFl_Gornus
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000461
		);
		m_szDialog= "MaFl_Gornus.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000462
	);
}

MaFl_Kanane
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000463
		);
		m_szDialog= "MaFl_Kanane.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000464
	);
}

//1차 전직 퀘스트(변경)NPC 추가
MaFl_Mustang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000465
		);
		m_szDialog= "MaFl_Mustang.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000466
	);
}

MaFl_Andy
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000467
		);
		m_szDialog= "MaFl_Andy.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000468
	);
}

MaFl_Langdrong
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000469
		);
		m_szDialog= "MaFl_Langdrong.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000470
	);
}

MaFl_Hyuit
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000471
		);
		m_szDialog= "MaFl_Hyuit.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000472
	);
}

MaFl_Elic
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000473
		);
		m_szDialog= "MaFl_Elic.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000474
	);
}

MaFl_Maki
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000475
		);
		m_szDialog= "MaFl_Maki.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000476
	);
}

MaFl_Goripeg
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000477
		);
		m_szDialog= "MaFl_Goripeg.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000478
	);
}

MaFl_Kidmen
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000479
		);
		m_szDialog= "MaFl_Kidmen.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000480
	);
}

MaFl_Hastan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000481
		);
		m_szDialog= "MaFl_Hastan.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000482
	);
}

MaFl_Rudvihil
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000483
		);
		m_szDialog= "MaFl_Rudvihil.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000484
	);

}

MaFl_Ancimys
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000485
		);
		m_szDialog= "MaFl_Ancimys.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000486
	);
}

MaFl_Martinyc
{
	setting
	{
		AddMenu( MMI_DIALOG );
				
		SetImage
		(
		IDS_CHARACTER_INC_000487
		);
		m_szDialog= "MaFl_Martinyc.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000488
	);
}

MaFl_FlaMayor	// 폴라리네 시장
{
	setting
	{
//		SetEquip( II_ARM_F_CHR_DRESS01HAT, II_ARM_F_CHR_DRESS01SUIT, II_ARM_F_CHR_DRESS01GLOVES, II_ARM_F_CHR_DRESS01SHOES );
//		SetFigure( MI_FEMALE, 0, 0xffffaa88, 1);
		
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SECRET_TAXRATES_CHECK );
	//	AddMenu( MMI_USAKAWIBAWIBOCOUPON2011 );
	//	AddMenu( MMI_POR_2012KAWIBAWIBOCUPONMENU );	//가위바위보 이벤트 메뉴

		SetImage
		(
		IDS_CHARACTER_INC_000489
		);
		m_szDialog= "MaFl_FlaMayor.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000490
	);
}

MaFl_Official
{
	setting
	{
		AddMenu( MMI_DIALOG );
				
		SetImage
		(
		IDS_CHARACTER_INC_000491
		);
		m_szDialog= "MaFl_Official.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000492
	);
}

MaFl_Gergantes
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000493
		);
		m_szDialog= "MaFl_Gergantes.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000494
	);
}

//1차 전직 퀘스트(변경) 추가 NPC
MaSa_Wingyei
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000495
		);
		m_szDialog= "MaSa_Wingyei.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000496
	);
}

MaSa_Hee
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000497
		);
		m_szDialog= "MaSa_Hee.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000498
	);
}

MaSa_Lopaze
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000499
		);
		m_szDialog= "MaSa_Lopaze.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000500
	);
}

MaSa_Helgar
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//AddMenu( MMI_CHRISTMAS_EVENT_05_2014 );
		SetImage
		(
		IDS_CHARACTER_INC_000501
		);
		m_szDialog= "MaSa_Helgar.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000502
	);

}

MaSa_Heltung
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000503
		);
		m_szDialog= "MaSa_Heltung.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000504
	);
}

MaSa_QueerCollector
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000505
		);
		m_szDialog= "MaSa_QueerCollector.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000506
	);
}

MaSa_Bowler
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000507
		);
		m_szDialog= "MaSa_Bowler.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000508
	);
}

MaSa_JeongHwa
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_000509
		);
		m_szDialog= "MaSa_JeongHwa.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000510
	);
}

MaSa_Porgo
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_000511
		);
		m_szDialog= "MaSa_Porgo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000512
	);
}

MaSa_SainMayor
{
	setting
	{
//		SetEquip( II_ARM_F_CHR_DRESS04HAT, II_ARM_F_CHR_DRESS04SUIT, II_ARM_F_CHR_DRESS04GLOVES, II_ARM_F_CHR_DRESS04SHOES );
//		SetFigure( MI_FEMALE, 0, 0xfffe5500, 1 );

		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SECRET_TAXRATES_CHECK );
		SetImage
		(
			IDS_CHARACTER_INC_000513
		);
		m_szDialog= "MaSa_SainMayor.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000514
	);
}

MaSa_Gothante
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000515
		);
		m_szDialog= "MaSa_Gothante.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000516
	);
}

MaSa_Rovanett
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
			IDS_CHARACTER_INC_000517
		);
		m_szDialog= "MaSa_Rovanett.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000518
	);
}

MaDa_Colar
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000519
		);
		m_szDialog= "MaDa_Colar.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000520
	);
}

MaDa_Amadolka
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
		IDS_CHARACTER_INC_000521
		);
		m_szDialog= "MaDa_Amadolka.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000522
	);
}

//가정의 달 이벤트 NPC
MaFl_Nina
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000523
		);
		m_szDialog= "MaFl_Nina.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000524
	);
}

MaFl_ChiChi
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000525
		);
		m_szDialog= "MaFl_ChiChi.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000526
	);
}

MaFl_PiPi
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000527
		);
		m_szDialog= "MaFl_PiPi.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000528
	);
}


MaFl_Loyah
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_000529		
		);
		m_szDialog= "MaFl_Loyah.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000530
	);
}

MaSa_MaYun
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_000531	
		);
		m_szDialog= "MaSa_MaYun.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000532
	);
}

MaFl_SsoTta
{
	Setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_000533
		);
		m_szDialog= "MaFl_SsoTta.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000534
	);
}

MaDa_Karanduru
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_WEA_SWT_BASTAR, II_ARM_F_KIN_HELMET04, II_ARM_F_KIN_SUIT04, II_ARM_F_KIN_GAUNTLET04, II_ARM_F_KIN_BOOTS04 );
		SetFigure( MI_FEMALE, 0, 0xff000000, 2 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000535	
		);
		m_szDialog= "MaDa_Karanduru.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000536
	);
}

MaFl_Hormes
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000537
		);
		m_szDialog= "MaFl_Hormes.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000538
	);
}

MaFl_Kurumin
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000539
		);
		m_szDialog= "MaFl_Kurumin.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000540
	);
}

MaDa_Lobiet
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_RIN_SUIT06, II_ARM_F_RIN_GAUNTLET06, II_ARM_F_RIN_BOOTS06 );
		SetFigure( MI_FEMALE, 0, 0xffffffff, 4 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000541
		);
		m_szDialog= "MaDa_Lobiet.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000542
	);
}

MaDa_Boneper
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000543
		);
		m_szDialog= "MaDa_Boneper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000544
	);
}

MaDa_Corel
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_WEA_SWO_BLUEJADE, II_ARM_F_BLA_HELMET04, II_ARM_F_BLA_SUIT04, II_ARM_F_BLA_GAUNTLET04, II_ARM_F_BLA_BOOTS04 );
		SetFigure( MI_FEMALE, 0, 0xff00ff00, 0 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000545
		);
		m_szDialog= "MaDa_Corel.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000546
	);
}

MaFl_Guabrill
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000547
		);
		m_szDialog= "MaFl_Guabrill.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000548
	);
}

MaFl_Ata
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000549
		);
		m_szDialog= "MaFl_Ata.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000550
	);
}

MaDa_Jeperdy
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_RIN_SUIT06, II_ARM_F_RIN_GAUNTLET06, II_ARM_F_RIN_BOOTS06 );
		SetFigure( MI_FEMALE, 1, 0xffffffff, 4 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000551
		);
		m_szDialog= "MaDa_Jeperdy.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000552
	);
}

MaDa_Sencyrit
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000553
		);
		m_szDialog= "MaDa_Sencyrit.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000554
	);
}

MaDa_Ride
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_WEA_KNU_EDOREN,  II_ARM_F_BIL_HELMET04, II_ARM_F_BIL_SUIT04, II_ARM_F_BIL_GAUNTLET04, II_ARM_F_BIL_BOOTS04 );
		SetFigure( MI_FEMALE, 0, 0xff00ff88, 1 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000555
		);
		m_szDialog= "MaDa_Ride.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000556
	);
}

MaFl_Domek
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000557
		);
		m_szDialog= "MaFl_Domek.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000558
	);
}

MaFl_Segho
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000559
		);
		m_szDialog= "MaFl_Segho.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000560
	);
}

MaDa_Fera
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_RIN_SUIT06, II_ARM_F_RIN_GAUNTLET06, II_ARM_F_RIN_BOOTS06 );
		SetFigure( MI_FEMALE, 2, 0xffffffff, 4 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000561
		);
		m_szDialog= "MaDa_Fera.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000562
	);
}

MaDa_Capafe
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000563
		);
		m_szDialog= "MaDa_Capafe.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000564
	);
}

MaDa_Ellend
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_WEA_CHEE_SHAIT, II_ARM_F_RIN_HELMET04, II_ARM_F_RIN_SUIT04, II_ARM_F_RIN_GAUNTLET04, II_ARM_F_RIN_BOOTS04 );
		SetFigure( MI_FEMALE, 2, 0xff0f80ff, 3 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000565
		);
		m_szDialog= "MaDa_Ellend.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000566
	);
}

MaFl_Clamb
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000567
		);
		m_szDialog= "MaFl_Clamb.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000568
	);
}

MaFl_Teshar
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000569
		);
		m_szDialog= "MaFl_Teshar.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000570
	);
}

MaDa_Heedan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_RIN_SUIT06, II_ARM_F_RIN_GAUNTLET06, II_ARM_F_RIN_BOOTS06 );
		SetFigure( MI_FEMALE, 0, 0xffffffff, 4 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000571
		);
		m_szDialog= "MaDa_Heedan.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000572
	);
}

MaDa_Romvoette
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000573
		);
		m_szDialog= "MaDa_Romvoette.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000574
	);
}

MaDa_Cylor
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_WEA_WAN_MOIRA,  II_ARM_F_PSY_HELMET04, II_ARM_F_PSY_SUIT04, II_ARM_F_PSY_GAUNTLET04, II_ARM_F_PSY_BOOTS04 );
		SetFigure( MI_FEMALE, 0, 0xffff0088, 2 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000575
		);
		m_szDialog= "MaDa_Cylor.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000576
	);
}

MaFl_Cuarine
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000577
		);
		m_szDialog= "MaFl_Cuarine.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000578
	);
}

MaFl_Ryupang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000579
		);
		m_szDialog= "MaFl_Ryupang.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000580
	);
}

MaDa_Pereb
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_RIN_SUIT06, II_ARM_F_RIN_GAUNTLET06, II_ARM_F_RIN_BOOTS06 );
		SetFigure( MI_FEMALE, 1, 0xffffffff, 4 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000581
		);
		m_szDialog= "MaDa_Pereb.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000582
	);
}

MaDa_Shyniff
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000583
		);
		m_szDialog= "MaDa_Shyniff.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000584
	);
}

MaDa_Horison
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_WEA_STA_RUOFL, II_ARM_F_ELE_HELMET04, II_ARM_F_ELE_SUIT04, II_ARM_F_ELE_GAUNTLET04, II_ARM_F_ELE_BOOTS04 );
		SetFigure( MI_FEMALE, 0, 0xffff00ff, 0 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000585
		);
		m_szDialog= "MaDa_Horison.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000586
	);
}

MaFl_Cuzrill
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000587
		);
		m_szDialog= "MaFl_Cuzrill.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000588
	);
}

MaSa_Parine
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000589
		);
		m_szDialog= "MaSa_Parine.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000590
	);
}

MaDa_Condram
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_RIN_SUIT06, II_ARM_F_RIN_GAUNTLET06, II_ARM_F_RIN_BOOTS06 );
		SetFigure( MI_FEMALE, 2, 0xffffffff, 4 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000591
		);
		m_szDialog= "MaDa_Condram.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000592
	);
}

MaDa_Wendien
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000593
		);
		m_szDialog= "MaDa_Wendien.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000594
	);
}

MaFl_Tomba
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000595
		);
		m_szDialog= "MaFl_Tomba.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000596
	);
}

MaFl_Eoners
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000597
		);
		m_szDialog= "MaFl_Eoners.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000598
	);
}

MaFl_Ghalade
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000599
		);
		m_szDialog= "MaFl_Ghalade.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000600
	);
}

MaFl_Phoho
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000601
		);
		m_szDialog= "MaFl_Phoho.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000602
	);
}

MaDa_DarMayor
{
	
	Setting
	{
//		SetEquip( II_ARM_F_CHR_DRESS01HAT, II_ARM_F_CHR_DRESS01SUIT, II_ARM_F_CHR_DRESS01GLOVES, II_ARM_F_CHR_DRESS01SHOES );
//		SetFigure( MI_FEMALE, 0, 0xfffe5500, 1 );	
	
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SECRET_TAXRATES_CHECK );
		SetImage
		(
			IDS_CHARACTER_INC_000603
		);
		m_szDialog= "MaDa_DarMayor.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000604
	);
}

MaSa_Daz
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000605
		);
		m_szDialog= "MaSa_Daz.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000606
	);
}

// 이블리스 5형제
MaFl_Iblis01
{
	setting
	{
		//AddMenu( MMI_DIALOG );

		//AddMenu( MMI_THANKSGIVING_CAKE );
		AddMenu( MMI_THANKSBEAD_1 );
		AddMenu( MMI_THANKSBEAD_2 );
		AddMenu( MMI_THANKSBEAD_3 );
		AddMenu( MMI_THANKSBEAD_4 );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
		SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
		SetLang( LANG_GER );
		SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000607
		);
		//m_szDialog= "MaFl_Iblis01.txt";
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_000608
	);
}

MaFl_Iblis02
{
	setting
	{
		//AddMenu( MMI_DIALOG );
		AddMenu( MMI_THANKSGIVING_BALL );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000609
		);
		//m_szDialog= "MaFl_Iblis02.txt";
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_000610
	);
}

MaFl_Iblis03
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000611
		);
		m_szDialog= "MaFl_Iblis03.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000612
	);
}

MaFl_Iblis04
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000613
		);
		m_szDialog= "MaFl_Iblis04.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000614
	);
}

MaFl_Iblis05
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000615
		);
		m_szDialog= "MaFl_Iblis05.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000616
	);
}

MaFl_Colabear
{
	setting
	{
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_DRINK, -1, 100, 100, 1 );
		m_nStructure= SRT_GENERAL;
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000617
		);
		m_szDialog= "";
	}

	SetName
	(
	IDS_CHARACTER_INC_000618
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000619
	);
}

// 해외 가을 이벤트
MaFl_AutumnEvent01
{
	setting
	{
		AddMenu( MMI_DIALOG );     
		SetOutput( false );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000620
		);
		m_szDialog= "MaFl_AutumnEvent01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000621
	);
}

MaFl_AutumnEvent02
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000622
		);
		m_szDialog= "MaFl_AutumnEvent02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000623
	);
}

MaFl_AutumnEvent03
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false ); 
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000624
		);
		m_szDialog= "MaFl_AutumnEvent03.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000625
	);
}

MaFl_AutumnEvent04
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false ); 
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000626
		);
		m_szDialog= "MaFl_AutumnEvent04.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000627
	);
}

MaMa_PKNPC01
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SUMMON_ANGEL );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000630
		);
		m_szDialog= "MaMa_PKNPC01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000631
	);
}

MaFl_Postbox
{
	setting
	{
		AddMenu( MMI_POST );         
		SetImage
		(
			IDS_CHARACTER_INC_000632
		);
	}

	SetName
	(
		IDS_CHARACTER_INC_000633
	);
}

MaFl_Teacher01
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000634
		);
		m_szDialog= "MaFl_Teacher01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000635
	);
}

MaFl_Teacher02
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000636
		);
		m_szDialog= "MaFl_Teacher02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000637
	);
}

MaFl_Teacher03
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000638
		);
		m_szDialog= "MaFl_Teacher03.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000639
	);
}

MaFl_Cooker01
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000640
		);
		m_szDialog= "MaFl_Cooker01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000641
	);
}

MaFl_Cooker02
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000642
		);
		m_szDialog= "MaFl_Cooker02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000643
	);
}

MaFl_Arborday01 //국립공원 관리자
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000652
		);
		m_szDialog= "MaFl_Arborday01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000653
	);
}

MaFl_Arborday02 //푸른숲 파수꾼
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000654
		);
		m_szDialog= "MaFl_Arborday02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000655
	);
}

MaFl_Arborday03 //묘목 관리자
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000656
		);
		m_szDialog= "MaFl_Arborday03.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000657
	);
}

MaFl_Arborday04 //환경운동가
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000658
		);
		m_szDialog= "MaFl_Arborday04.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000659
	);
}

MaFl_Pet
{
	setting
	{
		AddMenu( MMI_PET_STATUS );
		AddMenu( MMI_PET_RELEASE );
		SetImage
		(
			IDS_CHARACTER_INC_000660
		);
	}
}

MaFl_KAWIBAWIBO // 연습용 가위,바위,보 NPC
{
	setting
	{
		AddMenu( MMI_KAWIBAWIBO );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000644
		);
		m_szDialog= "MaFl_Kawibawibo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000645
	);
}

MaFl_FINDWORD // 연습용 영단어
{
	setting
	{
		AddMenu( MMI_FINDWORD );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000646
		);
		m_szDialog= "MaFl_Findword.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000647
	);
}

MaFl_FIVESYSTEM  // 오곱NPC
{
	setting
	{
		AddMenu( MMI_FIVESYSTEM );
		
		SetOutput( false );
		
		SetImage
		(
                IDS_CHARACTER_INC_000648
		);
		m_szDialog= "MaFl_Fivesystem.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_000649
	);
}


MaFl_REASSEMBLE // 연습용 그림퍼즐
{
	setting
	{
		AddMenu( MMI_REASSEMBLE );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000650
		);
		m_szDialog= "MaFl_Reassemble.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000651
	);
}

MaFl_Ultimate // 연습용 제련 NPC
{
	setting
	{
		AddMenu( MMI_SMELT_MIXJEWEL );
		AddMenu( MMI_SMELT_JEWEL );
		AddMenu( MMI_SMELT_EXTRACTION );
		AddMenu( MMI_SMELT_CHANGEGWEAPON );
		AddMenu( MMI_SMELT_CHANGEUWEAPON );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000650
		);
		m_szDialog= "MaFl_Teacher01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000651
	);
}

MaFl_May // 5월 이벤트 
{
	setting
	{
		AddMenu( MMI_EVENT_MAY );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000650
		);
	}

	SetName
	(
		IDS_CHARACTER_INC_000661
	);
}

MaFl_KAWIBAWIBO01  //대만 6월 이벤트 가위바위보 npc
{
	setting
	{
		AddMenu( MMI_KAWIBAWIBO );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000664
		);
		m_szDialog= "MaFl_KAWIBAWIBO01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000665
	);
}

MaFl_Pang //필리핀 네슬레 이벤트 (1차)
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000662
		);
		m_szDialog= "MaFl_Pang.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000663
	);
}

MaFl_Nestle02_1 //필리핀 네슬레 이벤트 (2차)
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000680
		);
		m_szDialog= "MaFl_Nestle02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000681
	);
}

MaFl_Nestle02_2 //필리핀 네슬레 이벤트 (2차)
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000682
		);
		m_szDialog= "MaFl_Nestle02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000683
	);
}

MaFl_Nestle02_3 //필리핀 네슬레 이벤트 (2차)
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000684
		);
		m_szDialog= "MaFl_Nestle02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000685
	);
}

MaFl_Nestle03 //필리핀 네슬레 이벤트 (3차)
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000686
		);
		m_szDialog= "MaFl_Nestle03.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000687
	);
}

MaDa_RedRobeMan   // 의문의 로브 사내(레카스)  
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000666
		);
		m_szDialog= "MaDa_RedRobeMan.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000667
	);
}

MaDa_RedRobeGirl   // 의문의 로브 소녀(리시스의 화신)  
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_LEGEND_SKILLUP );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000668
		);
		m_szDialog= "MaDa_RedRobeGirl.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000669
	);
}

MaFl_PetTamer  // 펫 테이머
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_PET_FOODMILL );
		AddMenu( MMI_PET_EGG01 );
		AddMenu( MMI_PET_RES );
		AddMenu( MMI_PET_RES01 );
                AddMenu( MMI_PET_AWAK_CANCEL );
                AddMenu( MMI_RENAME_CANCEL );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000670
		);
		m_szDialog= "MaFl_PetTamer.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000671
	);
}

MaDa_GateKeeper   // 게이트 키퍼
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000672
		);
		m_szDialog= "MaDa_GateKeeper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000673
	);
}

MaFl_July01   // 2007년 일본 칠석이벤트01
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000674
		);
		m_szDialog= "MaFl_July01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000675
	);
}

MaFl_July02   // 2007년 일본 칠석이벤트02
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000676
		);
		m_szDialog= "MaFl_July02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000677
	);
}

MaFl_Bobochan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SMELT_CHANGEGWEAPON );  // 유니크 웨폰 변환
		AddMenu( MMI_SMELT_CHANGEUWEAPON );  // 얼터멋 웨폰 변환
		AddMenu( MMI_ATTRIBUTE );  // 속성제련 제거
		AddMenu( MMI_PIERCING );  // 피어싱
		AddMenu( MMI_SMELT_REMOVE_PIERCING );  // 피어싱 옵션 제거
		AddMenu( MMI_SMELT_REMOVE_JEWEL );  // 얼터멋웨폰 보석 제거
		AddMenu( MMI_SMELT_SAFETY_GENERAL );   // 안전제련(일반)
		AddMenu( MMI_SMELT_SAFETY_ACCESSORY );  // 안전제련(액세서리)
		AddMenu( MMI_SMELT_SAFETY_PIERCING );  // 안전제련(피어싱)
		AddMenu( MMI_SMELT_SAFETY_ELEMENT ); //안전제련(속성)
		AddMenu( MMI_SMELT_SAFETY_COSTUME ); // 안전제련(코스튬)
		AddMenu( MMI_SMELT_MIXCOSTUME ); // 코스튬 합성
		AddMenu( MMI_SMELT_MIXMATERIAL ); // 강화스크롤 합성

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000678
		);
		m_szDialog= "MaFl_Bobochan.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000679
	);
}

MaFl_KAWIBAWIBO02  //국내 가위바위보 이벤트
{
	setting
	{
		AddMenu( MMI_KAWIBAWIBO );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000664
		);
		m_szDialog= "MaFl_KAWIBAWIBO01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000665
	);
}

MaFl_KAWIBAWIBO03  //국내 가위바위보 이벤트
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000688
		);
		m_szDialog= "MaFl_KAWIBAWIBO03.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000689
	);
}

MaFl_StrangeCollector  //국내 비공정 재료를 사수하라 이벤트 //이상한 수집가
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000690
		);
		m_szDialog= "MaFl_StrangeCollector.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000691
	);
}

MaFl_Amos	//1:1 길드대전 매니저 아모스
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GUILDCOMBAT_1TO1_OFFER );  //신청하기
		AddMenu( MMI_GUILDCOMBAT_1TO1_OFFERSTATE );  //신청현황
		AddMenu( MMI_GUILDCOMBAT_1TO1_ENTRANCE );  //입장
		AddMenu( MMI_GUILDCOMBAT_1TO1_SELECTION );  //참가자 구성
		AddMenu( MMI_GUILDCOMBAT_1TO1_GUIDE_ENTRY );  //참가 안내
		AddMenu( MMI_GUILDCOMBAT_1TO1_GUIDE_RULE );  //규칙 안내
		AddMenu( MMI_GUILDCOMBAT_1TO1_GUIDE_WIN );  //승리조건 안내
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000692
		);
		m_szDialog= "MaFl_Amos.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000693
	);
}
	
MaFl_Annie	//1:1 길드대전 매니저 애니
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GUILDCOMBAT_1TO1_CANCEL );  //취소하기
		AddMenu( MMI_GUILDCOMBAT_1TO1_REPAYMENT );  //신청금 반환
		AddMenu( MMI_GUILDCOMBAT_1TO1_GUIDE_PRIZE );  //상품 안내
		AddMenu( MMI_GUILDCOMBAT_1TO1_GUIDE_TEX );  //수수료 안내
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000694
		);
		m_szDialog= "MaFl_Annie.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000695
	);
}

MaFl_Waforu	//레드칩 상인 와포루
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		SetVenderType(1);

		AddVenderItem2(0, 	II_CHR_FOO_COO_REMANTIS	);
		AddVenderItem2(0, 	II_GEN_FOO_CARBONARA	);
		AddVenderItem2(0, 	II_GEN_FOO_PENNE	);
		AddVenderItem2(0, 	II_GEN_FOO_LASAGNE	);
		AddVenderItem2(0, 	II_GEN_MAT_OPERCID	);
		AddVenderItem2(0, 	II_GEN_MAT_ORICHALCUM02	);
		AddVenderItem2(0, 	II_SYS_SYS_SCR_BOX_PIERCECARD_7	);
		AddVenderItem2(0, 	II_SYS_SYS_SCR_BOX_PIERCECARD_A	);
		AddVenderItem2(0, 	II_GEN_GEM_GEM_RISISGEM	);

		AddVenderItem2(1, 	II_ARM_LC_HARPYNESS_CAP_M	);
		AddVenderItem2(1, 	II_ARM_LC_HARPYNESS_CAP_F	);
		AddVenderItem2(1, 	II_ARM_LC_BIGFOOT_CAP_M	);
		AddVenderItem2(1, 	II_ARM_LC_BIGFOOT_CAP_F	);
		AddVenderItem2(1, 	II_ARM_LC_CLOCKWORK_CAP_M	);
		AddVenderItem2(1, 	II_ARM_LC_CLOCKWORK_CAP_F	);
		AddVenderItem2(1, 	II_ARM_LC_GPOTATO_CAP_M	);
		AddVenderItem2(1, 	II_ARM_LC_GPOTATO_CAP_F	);

		AddVenderItem2(2, 	II_SYS_VIS_LV2_STR_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_DEX_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_INT_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_STA_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_DMG_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_SPELLRATE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_CRIRATE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_BLOMELEE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_BLRANGE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_CRITICAL_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_CRIBONUS_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_SPEED_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_HITRATE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_ATKSPEED_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_ATKPOWER_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_ADJDEF_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_ADDMAGIC_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_PARRY_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_HPMAX_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_KILLHP_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_MONSTERDMG_01	);

		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_ARIES	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_TAURUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_GEMINI	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_CANCER	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_LEO	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_VIRGO	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_LIBRA	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_SCORPIUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_SAGITTARIUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_CAPRICORNUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_AQUARIUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_PISCES	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_OPHIUCHUS	);

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000696
		);
		m_szDialog= "MaFl_Waforu.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000697
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001214
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_001215
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_001216
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_001217
	);

}

MaFl_COLINSE  // 채집관리인 콜린스
{
	setting
	{
		AddMenu( MMI_COLLECT01 );
		AddMenu( MMI_COLLECT02 );
		AddMenu( MMI_COLLECT03 );
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_COLLECTER, -1, 151, 151, 1 );
 		AddVendorItem( 0, IK3_SCROLL,    -1, 151, 151, 1 );
		SetImage
		(
                IDS_CHARACTER_INC_000698
		);
		m_szDialog= "MaFl_Colinse.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_000699
	);

	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000040
	);
}

MaFl_Santa01 //크리스마스 황금사과교환 산타
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GOLDAPPLE );
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
		//SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000700
		);
		m_szDialog= "MaFl_Santa01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000701
	);
}

MaFl_Helper
{
	setting
	{
		SetOutput( false );

		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NPC_BUFF );
//		( SKILL ID, 스킬레벨, 가능한 플레이어 최소, 최대 레벨, 지속시간(ms) )
		SetBuffSkill( SI_GEN_EVE_QUICKSTEP, 2, 1, 30, 3600000 );
		SetBuffSkill( SI_GEN_EVE_HASTE, 2, 1, 30, 3600000 );
		SetBuffSkill( SI_GEN_EVE_HEAPUP, 1, 1, 30, 3600000 );
		SetBuffSkill( SI_GEN_EVE_ACCURACY, 1, 1, 30, 3600000 );
		SetImage
		(
			IDS_CHARACTER_INC_000703
		);
		m_szDialog= "MaFl_Helper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000704
	);
}

MaFl_Harold
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_ARENA_EXIT );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000705
		);
		m_szDialog= "MaFl_Harold.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000706
	);
}

MaFl_Dick
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
                AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		AddVendorItem( 1, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 1, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 2, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_PILL, -1, 1, 3, 50 );
		AddVendorItem( 3, IK3_ARROW, -1, 5, 5, 50 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000707
		);
		m_szDialog= "MaFl_Dick.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000708
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000421
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000422
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000423
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000424
	);
}

MaFl_Happy_TWN
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_EVENT_HAPPY_TWN );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000709
		);
		m_szDialog= "MaFl_Happy_TWN.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000710
	);
}

MaFl_Ray
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_ARENA_ENTER );
		SetOutput( true );
	//	SetLang( LANG_KOR );
		SetLang( LANG_USA );
		SetLang( LANG_JAP );
		SetLang( LANG_THA );
		SetLang( LANG_TWN );
		SetLang( LANG_GER );
		SetLang( LANG_FRE );
		SetLang( LANG_PHP );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000711
		);
		m_szDialog= "MaFl_Ray.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000712
	);
}

MaFl_Happy_USA
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_EVENT_HAPPY_USA2010 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000709
		);
		m_szDialog= "MaFl_Happy_TWN.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000710
	);
}

MaFl_ForestManager//숲 관리인
{
	setting
	{
		AddMenu( MMI_DIALOG );
	//	AddMenu( MMI_COSTUME_EXCHANGE01 );
	//	AddMenu( MMI_COSTUME_EXCHANGE02 );
	//	AddMenu( MMI_COSTUME_EXCHANGE03 );
	//	AddMenu( MMI_COSTUME_EXCHANGE04 );
	//	AddMenu( MMI_COSTUME_EXCHANGE05 );
	//	AddMenu( MMI_COSTUME_EXCHANGE06 );
	//	AddMenu( MMI_COSTUME_EXCHANGE07 );

		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	
		SetImage
		(
			IDS_CHARACTER_INC_000713
		);
		m_szDialog= "MaFl_ForestManager.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000714
	);
}

MaFl_CollectorManager
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000715
		);
		m_szDialog= "MaFl_CollectorManager.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000716
	);
}

MaSa_Karin_EVENT
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000717
		);
		m_szDialog= "MaSa_Karin_EVENT.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000718
	);
}

MaFl_Demian_EVENT//가위바위보 데미안
{
	setting
	{
		//AddMenu( MMI_EVENT_TRADE_ASIA );
		AddMenu( MMI_KAWIBAWIBO );
		//AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SCROLL, -1, 30, 30, 50 );

		SetOutput( false );
		
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

			
		SetImage
		(
			IDS_CHARACTER_INC_000719
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000720
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001232
	);

}


MaFl_SecretRoom_EAST
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SECRET_OFFERSTATE );
		AddMenu( MMI_SECRET_SELECTION );
		AddMenu( MMI_SECRET_OFFER );
		AddMenu( MMI_SECRET_TAXRATES_CHECK );
		AddMenu( MMI_SECRET_ENTRANCE );
		AddMenu( MMI_SECRET_BOARD );
		AddMenu( MMI_SECRET_CANCEL );
		//AddMenu( MMI_TRADE );
		AddVendorItem( 0, IK3_ULTIMATE, -1, 200, 200, 50 );
		SetImage
		(
			IDS_CHARACTER_INC_000721
		);
		m_szDialog= "MaFl_SecretRoom_EAST.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000722
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000780
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000781
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000782
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000783
	);
}

MaDa_SecretRoom_WEST
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SECRET_OFFERSTATE );
		AddMenu( MMI_SECRET_SELECTION );
		AddMenu( MMI_SECRET_OFFER );
		AddMenu( MMI_SECRET_ENTRANCE );
		AddMenu( MMI_SECRET_BOARD );
		AddMenu( MMI_SECRET_TAXRATES_CHECK );
		AddMenu( MMI_SECRET_ENTRANCE_1 );
		AddMenu( MMI_SECRET_CANCEL );
		AddMenu( MMI_TRADE );
		AddVendorItem( 0, IK3_ULTIMATE, -1, 200, 200, 50 );
		SetImage
		(
			IDS_CHARACTER_INC_000723
		);
		m_szDialog= "MaFl_SecretRoom_WEST.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000724
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000784
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000785
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000786
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000787
	);
}

MaFl_Priest	//(독일, 프랑스 퍼즐 이벤트)
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_REASSEMBLE );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000725
		);
		m_szDialog= "MaFl_Priest.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000726
	);
}

MaFl_ForestManager02
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000727
		);
		m_szDialog= "MaFl_ForestManager.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000728
	);
}

MaFl_PrepaidCard
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000729
		);
		m_szDialog= "MaFl_PrepaidCard.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000730
	);
}

MaFl_July03   // 2008년 일본 칠석이벤트01
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000731
		);
		m_szDialog= "MaFl_July03.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000732
	);
}

MaFl_July04   // 2008년 일본 칠석이벤트02 
{
	setting
	{
		SetEquip( II_ARM_F_CHR_DRESS01HAT, II_ARM_F_CHR_DRESS01SUIT, II_ARM_F_CHR_DRESS01GLOVES, II_ARM_F_CHR_DRESS01SHOES );
		SetFigure( MI_FEMALE, 0, 0xffffaa88, 1);
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000733
		);
		m_szDialog= "MaFl_July04.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000734
	);
}

MaFl_KINGAIDE  // 군주 보좌관
{
	setting
	{
		AddMenu( MMI_LORD_INFO );        // 군주 안내 창
		AddMenu( MMI_LORD_TENDER );      // 군주 후보 입찰 창
      		AddMenu( MMI_LORD_VOTE );        // 군주 투표 창                              
		AddMenu( MMI_LORD_STATE );       // 후보 등록 현황 창
		AddMenu( MMI_LORD_EVENT );       // 군주 전용 이벤트 창
		// AddMenu( MMI_LORD_RPINFO );      // 입찰금 안내창
                
		SetOutput( true );

               	//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000735
		);
		m_szDialog= "MaFl_KINGAIDE.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000736
	);
}

MaFl_CardMaster  // 카드 마스터
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//AddMenu( MMI_EXCHANGE_WEAPONCARD );     
		//AddMenu( MMI_EXCHANGE_ARMORCARD );
		AddMenu( MMI_CARD_UPGRADE );
		AddMenuLang( LANG_PHP, MMI_EVENT_FITA )
		//AddMenu( MMI_GENERATERCARD2011 ); //2011 퍼즐 이벤트 
		

                //SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000737
		);
		m_szDialog= "MaFl_CardMaster.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000738
	);
}

MaFl_HEAVENMAN  // 심연의 탑 관리인
{
	setting
	{
		AddMenu( MMI_HEAVEN_TOWER );                                       
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000739
		);
		m_szDialog= "MaFl_HEAVENMAN.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000740
	);
}

MaFl_Peach  // [보석 전문가] 피치
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE );
		AddVendorItem( 0, IK3_GENERAL_RANDOMOPTION_GEN, -1, 190, 190, 100 );
		AddVendorItem( 0, IK3_SYSTEMPET_RANDOMOPTION_GEN, -1, 190, 190, 100 );
		AddVendorItem( 0, IK3_STAT_DICE, -1, 200, 200, 999 );
		AddMenu( MMI_SMELT_EXTRACTION );  // 보석 추출
		AddMenu( MMI_SMELT_MIXJEWEL );  // 빛나는 오리칼쿰 생성
		AddMenu( MMI_SMELT_JEWEL );  // 얼터멋 웨폰 보석 합성
		AddMenu( MMI_LVREQDOWN_CANCEL );  // 착용 레벨 하락 취소
		AddMenu( MMI_SMELT_REMOVE_JEWEL_COSTUME ); // 코스튬 보석 제거
		AddMenu( MMI_SMELT_JEWEL_COSTUME ); // 코스튬 보석 합성
        AddMenu( MMI_BLESSING_CANCEL );  //여신의 축복 취소

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000741
		);
		m_szDialog= "MaFl_Peach.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000742
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000743
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000049
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000049
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000049
	);
}

MaFl_Helper_ver12 //초보자 도우미 버프팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NPC_BUFF );
		
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_WEAPON_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_MALE_ARMOR_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_FEMALE_ARMOR_EXCHANGE_2015 );
		
//		( SKILL ID, 스킬레벨, 가능한 플레이어 최소, 최대 레벨, 지속시간(ms) )
		SetBuffSkill( SI_ASS_HEAL_PATIENCE,	7, 1, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_QUICKSTEP,	7, 1, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HASTE, 	7, 1, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CATSREFLEX,	7, 1, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CANNONBALL,	7, 1, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_MENTALSIGN,	7, 1, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HEAPUP, 	7, 1, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_BEEFUP,	7, 1, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_ACCURACY,	7, 1, 120, 3600000 );
		SetImage
		(
			IDS_CHARACTER_INC_000703
		);
		m_szDialog= "MaFl_Helper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000704
	);
}

MaFl_Helper_ver14 //초보자 도우미 버프팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NPC_BUFF );
		
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_WEAPON_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_MALE_ARMOR_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_FEMALE_ARMOR_EXCHANGE_2015 );
		
//		( SKILL ID, 스킬레벨, 가능한 플레이어 최소, 최대 레벨, 지속시간(ms) )
		SetBuffSkill( SI_ASS_HEAL_PATIENCE,	10, 15, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_QUICKSTEP,	10, 15, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HASTE, 	10, 15, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CATSREFLEX,	10, 15, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CANNONBALL,	10, 15, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_MENTALSIGN,	10, 15, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HEAPUP, 	10, 15, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_BEEFUP,	10, 15, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_ACCURACY,	10, 15, 120, 3600000 );
		SetImage
		(
			IDS_CHARACTER_INC_000703
		);
		m_szDialog= "MaFl_Helper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000704
	);
}

MaFl_Helper_ver15 //초보자 도우미 버프팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NPC_BUFF );
		
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_WEAPON_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_MALE_ARMOR_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_FEMALE_ARMOR_EXCHANGE_2015 );
		
//		( SKILL ID, 스킬레벨, 가능한 플레이어 최소, 최대 레벨, 지속시간(ms) )
		SetBuffSkill( SI_ASS_HEAL_PATIENCE,	12, 40, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_QUICKSTEP,	12, 40, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HASTE, 	12, 40, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CATSREFLEX,	12, 40, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CANNONBALL,	12, 40, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_MENTALSIGN,	12, 40, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HEAPUP, 	12, 40, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_BEEFUP,	12, 40, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_ACCURACY,	12, 40, 120, 3600000 );
		SetImage
		(
			IDS_CHARACTER_INC_000703
		);
		m_szDialog= "MaFl_Helper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000704
	);
}

MaFl_Helper_ver16 //초보자 도우미 버프팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NPC_BUFF );
		
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_WEAPON_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_MALE_ARMOR_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_FEMALE_ARMOR_EXCHANGE_2015 );
		
//		( SKILL ID, 스킬레벨, 가능한 플레이어 최소, 최대 레벨, 지속시간(ms) )
		SetBuffSkill( SI_ASS_HEAL_PATIENCE,	14, 65, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_QUICKSTEP,	14, 65, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HASTE, 	14, 65, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CATSREFLEX,	14, 65, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CANNONBALL,	14, 65, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_MENTALSIGN,	14, 65, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HEAPUP, 	14, 65, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_BEEFUP,	14, 65, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_ACCURACY,	14, 65, 120, 3600000 );
		SetImage
		(
			IDS_CHARACTER_INC_000703
		);
		m_szDialog= "MaFl_Helper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000704
	);
}

MaFl_Helper_ver17 //초보자 도우미 버프팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NPC_BUFF );
		
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_WEAPON_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_MALE_ARMOR_EXCHANGE_2015 );
	//	AddMenu( MMI_6TH_ANNIVERSARY_WEBZEN_FEMALE_ARMOR_EXCHANGE_2015 );
		
//		( SKILL ID, 스킬레벨, 가능한 플레이어 최소, 최대 레벨, 지속시간(ms) )
		SetBuffSkill( SI_ASS_HEAL_PATIENCE,	16, 90, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_QUICKSTEP,	16, 90, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HASTE, 	16, 90, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CATSREFLEX,	16, 90, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CANNONBALL,	16, 90, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_MENTALSIGN,	16, 90, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HEAPUP, 	16, 90, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_BEEFUP,	16, 90, 120, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_ACCURACY,	16, 90, 120, 3600000 );
		SetImage
		(
			IDS_CHARACTER_INC_000703
		);
		m_szDialog= "MaFl_Helper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000704
	);
}

MaFl_MiniWheel  // 작은 톱니바퀴 수집가
{
	setting
	{
		
		AddMenu( MMI_DIALOG );                                      
  	
  		SetOutput( false );
  		
  		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000744
		);
		m_szDialog= "MaFl_Miniwheel.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000745
	);
}

MaFl_EventBall  // 이벤트 구슬 수집가
{
	setting
	{
		AddMenu( MMI_DIALOG );    
		
		SetOutput( false );
		                     
  		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000746
		);
		m_szDialog= "MaFl_Eventball.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000747
	);
}

MaFl_FashionDesigner01  // 패션 디자이너 팡
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_FASHION_PHP );                                      
  		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000748
		);
	}

	SetName
	(
		IDS_CHARACTER_INC_000749
	);
}

MaFl_RedRobeGirl   // 의문의 로브 소녀(할로윈 이벤트용)  
{
	setting
	{
		//AddMenu( MMI_DIALOG );
		AddMenu( MMI_HALLOWEEN_EVENT_2014 );
		
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000750
		);
		//m_szDialog= "MaFl_RedRobeGirl.txt";
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_000751
	);
}

MaFl_RainbowStart   // 레인보우 레이스 담당자
{
	setting
	{
		AddMenu( MMI_LORD_RAINBOWAPPLICATION ); // 참가 신청
		AddMenu( MMI_LORD_RAINBOWWAIT ); // 정의
		AddMenu( MMI_LORD_RAINBOWRULE ); // 규칙
		AddMenu( MMI_LORD_RAINBOWTOPTEN ); // 지난 순위
		AddMenu( MMI_LORD_RAINBOWWIN ); // 상금 안내
		AddMenu( MMI_LORD_RAINBOWEND ); // 종료 확인

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000752
		);
		m_szDialog= "MaFl_RainbowStart";
	}

	SetName
	(
		IDS_CHARACTER_INC_000753
	);
}

MaFl_RainbowRed   // [무지개의 정령] 레드
{
	setting
	{
		AddMenu( MMI_LORD_RAINBOW_KAWIBAWIBO ); // 가위,바위,보
			
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000754
		);
		m_szDialog= "MaFl_RainbowRed.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000755
	);
}

MaFl_RainbowOrange   // [무지개의 정령] 오렌지
{
	setting
	{
		AddMenu( MMI_LORD_RAINBOW_DICE ); // 주사위 굴려 굴려
		
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000756
		);
		m_szDialog= "MaFl_RainbowOrange.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000757
	);
}

MaFl_RainbowYellow   // [무지개의 정령] 옐로우
{
	setting
	{
		AddMenu( MMI_LORD_RAINBOW_ARITHMETIC ); // 사칙연산

		SetOutput( false );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000758
		);
		m_szDialog= "MaFl_RainbowYellow.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000759
	);
}

MaFl_RainbowGreen   // [무지개의 정령] 그린
{
	setting
	{
		AddMenu( MMI_LORD_RAINBOW_STOPWATCH ); // 스톱워치

		SetOutput( false );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000760
		);
		m_szDialog= "MaFl_RainbowGreen.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000761
	);
}

MaFl_RainbowBlue   // [무지개의 정령] 블루
{
	setting
	{
		AddMenu( MMI_LORD_RAINBOW_TYPING ); // 황당 타자치기

		SetOutput( false );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000762
		);
		m_szDialog= "MaFl_RainbowBlue.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000763
	);
}

MaFl_RainbowIndogo  // [무지개의 정령] 인디고
{
	setting
	{
		AddMenu( MMI_LORD_RAINBOW_CARD ); // 기억해! 카드 맞추기 게임
	
		SetOutput( false );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000764
		);
		m_szDialog= "MaFl_RainbowIndogo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000765
	);
}

MaFl_RainbowViolet  // [무지개의 정령] 바이올렛
{
	setting
	{
		AddMenu( MMI_LORD_RAINBOW_LADDER ); // 기억해! 카드 맞추기 게임

		SetOutput( false );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000766
		);
		m_szDialog= "MaFl_RainbowViolet.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000767
	);
}

NPC_Door
	setting
	{
		AddMenu( MMI_RETURNTO_WORLD )
		AddMenu( MMI_VISIT_FRIEND )

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000768
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000769
	);
}

Mafl_Charlie
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddMenu( MMI_VISIT_MYROOM )
		AddMenu( MMI_VISIT_FRIEND )

		AddVendorItem( 0, IK3_BED, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_SOFA, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_WARDROBE, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_CLOSET, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_TABLE, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_CABINET, -1, 1, 30, 50 );

 		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000770
		);
		m_szDialog= "MaFl_Charlie.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000771
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000772
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000773
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000774
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000775
	);
}

MaFl_Snowman01  //아기눈사람
{
	setting
	{
		//AddMenu( MMI_DIALOG );
		//AddMenu( MMI_CHRISTMAS_EVENT_02_2014 );
		AddMenu( MMI_CHRISTWORK );		
		AddMenu( MMI_CHRISTMAS_EVENT_05_2014 );		
		//AddMenu( MMI_CHRISTMAS_EVENT_07_2014 );
		//AddMenu( MMI_TRADE );
		//AddVendorItem( 0, IK3_ULTIMATE, -1, 202, 202, 50 );

		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );

		SetImage
		(
		IDS_CHARACTER_INC_000776
		);
		m_szDialog= "";
		//m_szDialog= "Mafl_Snowman01.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000777
	);
	
	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001190
	);
}

MaFl_Snowman02
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
            	//SetMusic( BGM_NPC_SOLEMN );
		SetImage
		(
		IDS_CHARACTER_INC_000778
		);
		m_szDialog= "MaFl_Snowman02.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000779
	);
}

MaFl_Grahoo
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
            	//SetMusic( BGM_NPC_SOLEMN );
		SetImage
		(
		IDS_CHARACTER_INC_000788
		);
		m_szDialog= "MaFl_Grahoo.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000789
	);
}

MaFl_Aberoo
{
	setting
	{
		
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
        //SetMusic( BGM_NPC_SOLEMN );
		SetImage
		(
		IDS_CHARACTER_INC_000790
		);
		m_szDialog= "MaFl_Aberoo.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000791
	);
}

MaFl_Cook01
{
	setting
	{
		SetEquip( II_ARM_F_CHR_KOREAN03HAT, II_ARM_F_CHR_KOREAN03SUIT, II_ARM_F_CHR_KOREAN03SHOES );
		SetFigure( MI_FEMALE, 1, 0xff0f000f, 1 );
		SetOutput( false )
		AddMenu( MMI_DIALOG );
            	//SetMusic( BGM_NPC_SOLEMN );
		SetImage
		(
		IDS_CHARACTER_INC_000792
		);
		m_szDialog= "MaFl_Cook01.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000793
	);
}

MaFl_Alice
{
	setting
	{
		SetLang( LANG_KOR );
		AddMenu( MMI_DIALOG );
            	//SetMusic( BGM_NPC_SOLEMN );
		SetImage
		(
		IDS_CHARACTER_INC_000794
		);
		m_szDialog= "MaFl_Alice.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000795
	);
}

MaFl_Oasis
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
            	//SetMusic( BGM_NPC_SOLEMN );
		SetImage
		(
		IDS_CHARACTER_INC_000796
		);
		m_szDialog= "MaFl_Oasis.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000797
	);
}

MaFl_Karin
{
	setting
	{
		SetOutput(false);
		SetImage
		(
		IDS_CHARACTER_INC_000164
		);
		m_szDialog= "MaSa_Karin.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000165
	);
}

MaFl_July05   // 2009년 일본 칠석이벤트
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000798
		);
		m_szDialog= "MaFl_July04.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000799
	);
}

// 14차 신규 NPC
MaHa_Jano	// 자노
{
	setting
	{
		AddMenu( MMI_DIALOG );
		m_nStructure= SRT_QUESTOFFICE;
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000800
		);
		m_szDialog= "MaHa_Jano.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000801
	);
}

MaHa_Luca	// 루카
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		m_nStructure= SRT_GENERAL;
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		AddVendorItem( 0, IK3_PILL, -1, 4, 4, 25 );
		AddVendorItem( 1, IK3_REFRESHER, -1, 1, 5, 25 );
		AddVendorItem( 1, IK3_DRINK, -1, 1, 5, 25 );
		AddVendorItem( 2, IK3_BCHARM, -1, 20, 20, 25 );
		AddVendorItem( 2, IK3_RCHARM, -1, 20, 20, 25 );
		AddVendorItem( 2, IK3_ARROW, -1, 5, 5, 25 );
		AddVendorItem( 3, IK3_BLINKWING, -1, 1, 10, 100 );
		AddVendorItem( 3, IK3_TOWNBLINKWING, -1, 1, 10, 100 );

		SetImage
		(
		IDS_CHARACTER_INC_000802
		);
		m_szDialog= "MaHa_Luca.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000803
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000806
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000807
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000808
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000809
	);
}

MaHa_Vespu	// 베스푸
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SECRET_TAXRATES_CHECK );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000804
		);
		m_szDialog= "MaHa_Vespu.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000805
	);
}

MaHa_Lasa	// 라사
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000810
		);
		m_szDialog= "MaHa_Lasa.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000811
	);
}

MaHa_Ryan	// 라이언
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000812
		);
		m_szDialog= "MaHa_Ryan.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000813
	);
}

MaDa_Esof	// 이소프 4세
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000814
		);
		m_szDialog= "MaDa_Esof.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000815
	);
}

MaFl_Meron // 메론    //일본 5주년 기념 이벤트
{
	setting
	{
		SetEquip( II_ARM_F_CHR_COOK01HAT, II_ARM_F_CHR_COOK01SUIT, II_ARM_F_CHR_COOK01GLOVES, II_ARM_F_CHR_COOK01SHOES, II_ARM_S_CLO_MAS_GLASS03 );
		SetFigure( MI_FEMALE, 0, 0xffffaa88, 0);		
		AddMenu( MMI_DIALOG );
		SetOutput( false );
//		AddMenu( MMI_SECRET_TAXRATES_CHECK );

		SetImage
		(
		IDS_CHARACTER_INC_000816
		);
		m_szDialog= "MaFl_Meron.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000817
	);
}

MaFl_August //어거스틴(유럽 맥주 이벤트)
{
	setting
	{
	//	SetEquip( II_ARM_M_CHR_GERMAN01HAT, II_ARM_M_CHR_GERMAN01SUIT, II_ARM_M_CHR_GERMAN01GLOVES, II_ARM_M_CHR_GERMAN01SHOES );
	//	SetFigure( MI_FEMALE, 0, 0xffffaa88, 0);		
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_PHP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_JAP );	
		
		SetImage
		(
		IDS_CHARACTER_INC_000858
		);
		m_szDialog= "MaFl_August.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000819
	);
}


MaFl_Picksirose // 일본 할로윈 이벤트
{
	setting
	{ 
		SetOutput( false );
		SetEquip( II_ARM_F_CHR_GOTH01HAT, II_ARM_F_CHR_GOTH01SUIT, II_ARM_F_CHR_GOTH01GLOVES, II_ARM_F_CHR_GOTH01SHOES );
		SetFigure( MI_FEMALE, 0, 0xffffaa88, 0);
		
		SetImage
		(
		IDS_CHARACTER_INC_000820
		);
		m_szDialog= "MaFl_Picksirose.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000821
	);
}

MaFl_Ete // 에트
{
	setting
	{	

		AddMenu( MMI_DIALOG );
		AddMenu( MMI_QUIZ_ENTRANCE );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000822
		);
		m_szDialog= "MaFl_ete.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000823
	);
}

MaFl_Tonge // 통이
{
	setting
	{	
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_QUIZ_TELE_QUIZZONE );  
		AddMenu( MMI_QUIZ_EXIT );  
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000824
		);
		m_szDialog= "MaFl_tonge.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000825
	);
}

MaFl_BuffPet
{
	setting
	{
		AddMenu( MMI_BUFFPET_STATUS );
		AddMenu( MMI_BUFFPET_RELEASE );
	}
}

MaFl_Heroevent01 // 필리핀 Hero 이벤트 2탄
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
		SetImage
		(
		IDS_CHARACTER_INC_000826
		);
		m_szDialog= "MaFl_Heroevent01.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000827
	);
}

MaFl_MISSVTN // 미스베트남
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
		SetImage
		(
		IDS_CHARACTER_INC_000828
		);
		m_szDialog= "MaFl_missvtn.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000829
	);
}

MaFl_VANHARLEN // 유럽 뱀파이어 퀘스트 이벤트 npc
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
		SetLang( LANG_KOR );
		SetLang( LANG_USA );
		SetLang( LANG_JAP );
		SetLang( LANG_CHI );
		SetLang( LANG_THA );
		SetLang( LANG_TWN );
		SetLang( LANG_GER );
		SetLang( LANG_SPA );
		SetLang( LANG_FRE );
		SetLang( LANG_HK );
		SetLang( LANG_POR );
		SetLang( LANG_RUS );
		SetLang( LANG_PHP );
		SetLang( LANG_ID );
		
		SetImage
		(
		IDS_CHARACTER_INC_000830
		);
		m_szDialog= "MaFl_vanharlen.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000831
	);
}


MaFl_TELEPORTER // 3급일반 길드하우스 텔레포터 npc
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TELEPORTER ); 
		AddTeleport( 7161, 3264 ); //플라리스
		AddTeleport( 8321, 3720 ); //세인트 모닝
		AddTeleport( 5593, 3920 ); //다콘 1
		AddTeleport( 3896, 4378 ); //다콘 2
		AddTeleport( 3221, 3416 ); //다콘 3
		AddTeleport( 5933, 5393 ); //하르모닌
		
		SetOutput( false );

		SetImage
		(
		IDS_CHARACTER_INC_000832
		);
		m_szDialog= "MaFl_teleporter_03nomal.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000833
	);
}


MaFl_GUILDHOUSESALE
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GUILDHOUSE_CHARGE );	// 길드하우스 유지비
		AddMenu( MMI_GUILDHOUSE_SALE   );	// 길드하우스 구입
		AddMenu( MMI_GUILDHOUSE_ENTER   );	// 길드하우스 입장
		AddMenu( MMI_GUILDHOUSE_AUCTION01 ); // 길드하우스 중형 입찰
		SetImage
		(
		IDS_CHARACTER_INC_000834
		);
		m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000835
	);
}


NPC_GUILDHOUSE_DOOR
	setting
	{
		AddMenu( MMI_GUILDHOUSE_OUT );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000836
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000837
	);
}


MaFl_CHRISTMAS_ROMEO	// 2009 일본 크리스마스 이벤트
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000838
		);
		m_szDialog= "MaFl_christmas_romeo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000839
	);
}

MaFl_CHRISTMAS_JULIET	// 2009 일본 크리스마스 이벤트
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000840
		);
		m_szDialog= "MaFl_christmas_juliet.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000841
	);
}

MaFl_TELEPORTER_3VETERAN // 3급 베테랑 길드하우스 텔레포터 npc
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TELEPORTER ); 
		AddTeleport( 7161, 3264 ); //플라리스
		AddTeleport( 8321, 3720 ); //세인트 모닝
		AddTeleport( 5593, 3920 ); //다콘 1
		AddTeleport( 3896, 4378 ); //다콘 2
		AddTeleport( 3221, 3416 ); //다콘 3
		AddTeleport( 5933, 5393 ); //하르모닌 마을
		AddTeleport( 7593, 4246 ); //마스던전
		AddTeleport( 9273, 3720 ); //리시스정원
		AddTeleport( 8629, 2178 ); //이블리스 던전
		AddTeleport( 3846, 3264 ); //데드월드니스 사막
		AddTeleport( 5076, 3958 ); //데카네스 던전
		AddTeleport( 3341, 1886 ); //볼케인 던전
		AddTeleport( 6644, 6450 ); //아미너스(일반)
		AddTeleport( 6781, 6062 ); //아미너스(전승)
		AddTeleport( 5270, 4722 ); //러스티아(일반)
		AddTeleport( 4909, 3456 ); //러스티아(전승)
		AddTeleport( 7086, 7097 ); //이스티아 캐니언
		AddTeleport( 6386, 8045 ); //드래드풀 던전 입구
		AddTeleport( 7248, 9137 ); //엘리운
		AddTeleport( 8258, 9398 ); //베히모스의 신전
		SetImage
		(
		IDS_CHARACTER_INC_000842
		);
		m_szDialog= "MaFl_teleporter_03veteran.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000843
	);
}


MaFl_TELEPORTER_2 // 2급 일반 길드하우스 텔레포터 npc
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TELEPORTER ); 
		AddTeleport( 7161, 3264 ); //플라리스
		AddTeleport( 8321, 3720 ); //세인트 모닝
		AddTeleport( 5593, 3920 ); //다콘 1
		AddTeleport( 3896, 4378 ); //다콘 2
		AddTeleport( 3221, 3416 ); //다콘 3
		AddTeleport( 5933, 5393 ); //하르모닌 마을
		AddTeleport( 7593, 4246 ); //마스던전
		AddTeleport( 9273, 3720 ); //리시스정원
		AddTeleport( 8629, 2178 ); //이블리스 던전
		AddTeleport( 3846, 3264 ); //데드월드니스 사막
		AddTeleport( 5076, 3958 ); //데카네스 던전
		AddTeleport( 3341, 1886 ); //볼케인 던전
		AddTeleport( 6644, 6450 ); //아미너스(일반)
		AddTeleport( 6781, 6062 ); //아미너스(전승)
		AddTeleport( 5270, 4722 ); //러스티아(일반)
		AddTeleport( 4909, 3456 ); //러스티아(전승)
		AddTeleport( 2698, 5227 );//유프레시아 일반
		AddTeleport( 2831, 5241 );//유프레시아 전승
		AddTeleport( 1842, 2753 );//헤르네오스 일반
		AddTeleport( 2035, 2261 );//헤르네오스 전승
		AddTeleport( 5178, 5279 );//산체르코호
		AddTeleport( 6567, 5081 );//산프레스호
		AddTeleport( 7086, 7097 ); //이스티아 캐니언
		AddTeleport( 6386, 8045 ); //드래드풀 던전 입구
		AddTeleport( 7248, 9137 ); //엘리운
		AddTeleport( 8258, 9398 ); //베히모스의 신전
		AddTeleport( 6010, 9254 ); //루엔데라 야영지
		AddTeleport( 5731, 8168 ); //지하동굴 칼가스 입구
		SetImage
		(
		IDS_CHARACTER_INC_001044
		);
		m_szDialog= "MaFl_teleporter_2.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001045
	);
}


MaFl_COMMONER03
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		m_nStructure= SRT_FOOD;
		SetImage
		(
		IDS_CHARACTER_INC_000844
		);
		m_szDialog= "MaFl_commoner03.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000845
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000046
	);

}


MaFl_COMMONER04
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		m_nStructure= SRT_FOOD;
		SetImage
		(
		IDS_CHARACTER_INC_000844
		);
		m_szDialog= "MaFl_commoner03.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000845
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000046
	);

}


MaDa_Icinis	// 대 스승 이시니스
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000846
		);
		m_szDialog= "MaDa_Icinis.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000847
	);
}

MaDa_Laydian	// 다콘 제련전문가
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SMELT_CHANGEGWEAPON );  // 유니크 웨폰 변환
		AddMenu( MMI_SMELT_CHANGEUWEAPON );  // 얼터멋 웨폰 변환
		AddMenu( MMI_ATTRIBUTE );  // 속성제련 제거
		AddMenu( MMI_PIERCING );  // 피어싱
		AddMenu( MMI_SMELT_REMOVE_PIERCING );  // 피어싱 옵션 제거
		AddMenu( MMI_SMELT_REMOVE_JEWEL );  // 얼터멋웨폰 보석 제거
		AddMenu( MMI_SMELT_SAFETY_GENERAL );   // 안전제련(일반)
		AddMenu( MMI_SMELT_SAFETY_ACCESSORY );  // 안전제련(액세서리)
		AddMenu( MMI_SMELT_SAFETY_PIERCING );  // 안전제련(피어싱)
		AddMenu( MMI_SMELT_SAFETY_ELEMENT ); //안전제련(속성)
		AddMenu( MMI_SMELT_SAFETY_COSTUME ); // 안전제련(코스튬)
		AddMenu( MMI_SMELT_MIXCOSTUME ); // 코스튬 합성
		AddMenu( MMI_SMELT_MIXMATERIAL ); // 강화스크롤 합성

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000848
		);
		m_szDialog= "MaDa_Laydian.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000849
	);
}

MaFl_Cupid	// [사랑의 천사]큐피드 신
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000850
		);
		m_szDialog= "MaFl_Cupid.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000851
	);
}

MaFl_Correspondent	// 신년 특파원
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_EVENT_LUCKYBOX );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000852
		);
		m_szDialog= "MaFl_Correspondent.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000853
	);
}

MaFl_Newbie	// 뉴비 지원담당관
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000854
		);
		m_szDialog= "MaFl_Newbie.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000855
	);
}

MaFl_Bubble	// 버블의 사제
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000856
		);
		m_szDialog= "MaFl_Bubble.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000857
	);
}

MaFl_Leprechaun //세인트 성 패트릭
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

		AddMenu( MMI_DIALOG );
		AddMenu( MMI_CLOVER_EVENT_2015 );
		AddMenu( MMI_SAINT2020 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000858
		);
		m_szDialog= "MaFl_Leprechaun.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000859
	);
}

MaFl_Cupid02
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000860
		);
		m_szDialog= "MaFl_Cupid02.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000861
	);
}

MaFl_EVENT_MASTER//부활절 NPC마스터
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_CHANGEGG01 );
	//	AddMenu( MMI_BORARING_EVENT );
		AddMenu( MMI_EASTERTICKET );
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );


		SetImage
		(
			IDS_CHARACTER_INC_000844
		);
		m_szDialog= "MaFl_eventmaster.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000863
	);
}

MaFl_LASA_EVENT
{
	setting
	{	
		SetOutput( false );
		AddMenu( MMI_KAWIBAWIBO );
		SetImage
		(
			IDS_CHARACTER_INC_000864
		);
		m_szDialog= "MaFl_Demian_EVENT.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000865
	);
}


MaFl_Babario //할로윈 이벤트 바바리오
{
	setting
	{		
		AddMenu( MMI_DIALOG );	
		SetOutput( false );
		SetLang( LANG_KOR );
		SetLang( LANG_USA );
		SetLang( LANG_JAP );
		SetLang( LANG_CHI );
		SetLang( LANG_THA );
		SetLang( LANG_TWN );
		SetLang( LANG_GER );
		SetLang( LANG_SPA );
		SetLang( LANG_FRE );
		SetLang( LANG_HK );
		SetLang( LANG_POR );
		SetLang( LANG_RUS );
		SetLang( LANG_PHP );
		SetLang( LANG_ID );

		SetImage
		(
		IDS_CHARACTER_INC_000866
		);
//		m_szDialog= "MaFl_Babario.txt";
		m_szDialog= "MaFl_Leprechaun.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000867
	);
}

MaFl_WORLDCUP2010_KOR //풋볼메신저
{
	setting
	{	
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
			
		AddMenu( MMI_EVENT_WORLDCUP10_KOR );
		SetImage
		(
		IDS_CHARACTER_INC_000868
		);
//		m_szDialog= "MaFl_Babario.txt";
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000869
	);
}

MaFl_Bullsfestival //투우사 이벤트 불소
{	
	setting
	{
		AddMenu( MMI_DIALOG );	
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	
	//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000870 
		);
		m_szDialog= "MaFl_Bullsfestival.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000871 
	);
}



//16차 NPC


MaEw_Ruidan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_RANK_GUILD ); // 길드랭킹1
		AddMenu( MMI_RANK_WAR ); // 길드랭킹2
		AddMenu( MMI_RANK_INFO ); // 길드랭킹3
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );
		m_nStructure= SRT_PUBLICOFFICE;
		SetImage
		(
		IDS_CHARACTER_INC_000872
		);
		m_szDialog= "MaEw_Ruidan.txt";
	}
	SetName
	(
	IDS_CHARACTER_INC_000873
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);
}


MaEw_Huntrang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_LORDK_WEA_CHANGE );	
		AddMenu( MMI_155_STORMB_WEA_CHANGE );	
		AddMenu( MMI_155_CRACKS_WEA_CHANGE );	
		AddMenu( MMI_155_WINDL_WEA_CHANGE );	
		AddMenu( MMI_155_FLOR_WEA_CHANGE );	
		AddMenu( MMI_155_FORCEM_WEA_CHANGE );	
		AddMenu( MMI_155_MENT_WEA_CHANGE );	
		AddMenu( MMI_155_ELEL_WEA_CHANGE );	
		AddMenu( MMI_155_SHEILD_BOOK_CHANGE );

		
		SetImage
		(
		IDS_CHARACTER_INC_000874 
		);
		m_szDialog= "MaEw_Huntrang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000875
	);
}


MaEw_Miorang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		m_nStructure= SRT_QUESTOFFICE;
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000876 
		);
		m_szDialog= "MaEw_Miorang.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000877
	);
}



MaEw_Mawrang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );

		AddVendorItem( 0, IK3_WAND, 12, 61, 80, 100 );
		AddVendorItem( 1, IK3_STAFF, 12, 61, 80, 100 );
		AddVendorItem( 3, IK3_SUIT, 12, 59, 100, 25 );
		AddVendorItem( 3, IK3_HELMET, 12, 59, 100, 25 );
		AddVendorItem( 3, IK3_GAUNTLET, 12, 59, 100, 25 );
		AddVendorItem( 3, IK3_BOOTS, 12, 59, 100, 25 );
		AddVendorItem( 0, IK3_WAND, 13, 61, 80, 100 );
		AddVendorItem( 1, IK3_STAFF, 13, 61, 80, 100 );
		AddVendorItem( 3, IK3_SUIT, 13, 59, 100, 25 );
		AddVendorItem( 3, IK3_HELMET, 13, 59, 100, 25 );
		AddVendorItem( 3, IK3_GAUNTLET, 13, 59, 100, 25 );
		AddVendorItem( 3, IK3_BOOTS, 13, 59, 100, 25 );
		AddVendorItem( 0, IK3_WAND, 4, 55, 100, 100 );
		AddVendorItem( 1, IK3_STAFF, 4, 55, 100, 100 );
		AddVendorItem( 2, IK3_BLINKWING, -1, 1, 2, 50 );
		AddVendorItem( 2, IK3_TOWNBLINKWING, -1, 1, 2, 50 );
		m_nStructure= SRT_MAGIC;
		SetImage
		(
		IDS_CHARACTER_INC_000880
		);
		m_szDialog= "MaEw_Mawrang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000881
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000285
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000286
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000287
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000288
	);
}


MaEw_Kanrang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddMenu( MMI_PIERCING );
		//AddMenu( MMI_PIERCING_REMOVE );
		//AddMenu( MMI_CHANGEELEM );
		AddVendorItem( 0, IK3_SWD, 6, 60, 100, 25 );
		AddVendorItem( 0, IK3_AXE, 6, 60, 100, 25 );
		AddVendorItem( 0, IK3_SWD, 1, 80, 100, 25 );
		AddVendorItem( 0, IK3_AXE, 1, 80, 100, 25 );
		AddVendorItem( 1, IK3_CHEERSTICK, 3, 60, 100, 50 );
		AddVendorItem( 1, IK3_KNUCKLEHAMMER, 3, 60, 100, 50 );
		AddVendorItem( 2, IK3_WAND, 4, 60, 100, 50 );
		AddVendorItem( 2, IK3_STAFF, 4, 60, 100, 50 );
		AddVendorItem( 3, IK3_YOYO, 2, 60, 100, 50 );
		AddVendorItem( 3, IK3_BOW, 2, 60, 100, 50 );
		m_nStructure= SRT_WEAPON;
		SetImage
		(
		IDS_CHARACTER_INC_000882
		);
		m_szDialog= "MaEw_Kanrang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000883
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000319
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000320
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000321
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000322
	);
}


MaEw_Ralbadan
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_ARENA_ENTER );
		SetOutput( true );
	//	SetLang( LANG_KOR );
		SetLang( LANG_USA );
		SetLang( LANG_JAP );
		SetLang( LANG_THA );
		SetLang( LANG_TWN );
		SetLang( LANG_GER );
		SetLang( LANG_FRE );
		SetLang( LANG_PHP );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000884
		);
		m_szDialog= "MaEw_Ralbadan.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000885
	);
}



MaEw_Relgantus
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000886 
		);
		m_szDialog= "MaEw_Relgantus.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000887
	);
}


MaEw_Miriun
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000888 
		);
		m_szDialog= "MaEw_Miriun.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000889
	);
}




MaEw_Karang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SUIT, 6, 59, 100, 17 );
		AddVendorItem( 0, IK3_HELMET, 6, 59, 100, 17 );
		AddVendorItem( 0, IK3_GAUNTLET, 6, 59, 100, 17 );
		AddVendorItem( 0, IK3_BOOTS, 6, 59, 100, 17 );
		AddVendorItem( 0, IK3_SUIT, 7, 59, 100, 17 );
		AddVendorItem( 0, IK3_HELMET, 7, 59, 100, 17 );
		AddVendorItem( 0, IK3_GAUNTLET, 7, 59, 100, 17 );
		AddVendorItem( 0, IK3_BOOTS, 7, 59, 100, 17 );
		AddVendorItem( 1, IK3_SUIT, 10, 59, 100, 17 );
		AddVendorItem( 1, IK3_HELMET, 10, 59, 100, 17 );
		AddVendorItem( 1, IK3_GAUNTLET, 10, 59, 100, 17 );
		AddVendorItem( 1, IK3_BOOTS, 10, 59, 100, 17 );
		AddVendorItem( 1, IK3_SUIT, 11, 59, 100, 17 );
		AddVendorItem( 1, IK3_HELMET, 11, 59, 100, 17 );
		AddVendorItem( 1, IK3_GAUNTLET, 11, 59, 100, 17 );
		AddVendorItem( 1, IK3_BOOTS, 11, 59, 100, 17 );
		AddVendorItem( 2, IK3_SUIT, 12, 59, 100, 17 );
		AddVendorItem( 2, IK3_HELMET, 12, 59, 100, 17 );
		AddVendorItem( 2, IK3_GAUNTLET, 12, 59, 100, 17 );
		AddVendorItem( 2, IK3_BOOTS, 12, 59, 100, 17 );
		AddVendorItem( 2, IK3_SUIT, 13, 59, 100, 17 );
		AddVendorItem( 2, IK3_HELMET, 13, 59, 100, 17 );
		AddVendorItem( 2, IK3_GAUNTLET, 13, 59, 100, 17 );
		AddVendorItem( 2, IK3_BOOTS, 13, 59, 100, 17 );
		AddVendorItem( 3, IK3_SUIT, 8, 59, 100, 17 );
		AddVendorItem( 3, IK3_HELMET, 8, 59, 100, 17 );
		AddVendorItem( 3, IK3_GAUNTLET, 8, 59, 100, 17 );
		AddVendorItem( 3, IK3_BOOTS, 8, 59, 100, 17 );
		AddVendorItem( 3, IK3_SUIT, 9, 59, 100, 17 );
		AddVendorItem( 3, IK3_HELMET, 9, 59, 100, 17 );
		AddVendorItem( 3, IK3_GAUNTLET, 9, 59, 100, 17 );
		AddVendorItem( 3, IK3_BOOTS, 9, 59, 100, 17 );
		m_nStructure= SRT_SHIELD;
		SetImage
		(
		IDS_CHARACTER_INC_000890
		);
		m_szDialog= "MaEw_Karang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000891
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000325
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000326
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000327
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000328
	);
}


MaEw_Kurang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SHIELD, -1, 49, 80, 100 );
		m_nStructure= SRT_BUCKLER;
		SetImage
		(
		IDS_CHARACTER_INC_000892
		);
		m_szDialog= "MaEw_Kurang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000893
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000305
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000306
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000307
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000308
	);
}


MaEw_Heirang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_STICK, -1, 1, 30, 100 );
		AddVendorItem( 1, IK3_BOARD, -1, 1, 30, 100 );
		AddVendorItem( 2, IK3_ACCEL, -1, 1, 1, 100 );
		m_nStructure= SRT_STATION;
		SetImage
		(
		IDS_CHARACTER_INC_000894
		);
		m_szDialog= "MaEw_Heirang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000895
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000267
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000268
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000269
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000270
	);
}


MaEw_Arang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		m_nStructure= SRT_FOOD;
		AddVendorItem( 0, IK3_INSTANT, -1, 1, 10, 100 );
		SetImage
		(
		IDS_CHARACTER_INC_000896
		);
		m_szDialog= "MaEw_Arang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000897
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000331
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000332
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000333
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000334
	);
}


MaEw_Maurang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 0, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 0, IK3_ARROW, -1, 5, 5, 50 );
		AddVendorItem( 1, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 1, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_CIDMIX, -1, 50, 50, 50 );
		AddVendorItem( 2, IK3_OPERMIX, -1, 50, 50, 50 );
		AddVendorItem( 2, IK3_MEAL, -1, 50, 50, 50 );
		AddVendorItem( 3, IK3_PILL, -1, 1, 3, 50 );
		m_nStructure= SRT_GENERAL;
		SetImage
		(
		IDS_CHARACTER_INC_000898
		);
		m_szDialog= "MaEw_Maurang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000899
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000948
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000263
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000949
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000261
	);
}



MaEw_Bato
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_FORCEM_F_CHANGE );	
		AddMenu( MMI_155_FORCEM_M_CHANGE );	
		
		SetImage
		(
		IDS_CHARACTER_INC_000900 
		);
		m_szDialog= "MaEw_Bato.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000901
	);
}



MaEw_Meialune
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_CRACKS_F_CHANGE );	
		AddMenu( MMI_155_CRACKS_M_CHANGE );
		
		SetImage
		(
		IDS_CHARACTER_INC_000902 
		);
		m_szDialog= "MaEw_Meialune.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000903
	);
}



MaEw_Hawrang
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_ELEL_F_CHANGE );	
		AddMenu( MMI_155_ELEL_M_CHANGE );	
		
		SetImage
		(
		IDS_CHARACTER_INC_000904 
		);
		m_szDialog= "MaEw_Hawrang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000905
	);
}


MaEw_Rutam
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SMELT_CHANGEGWEAPON );  // 유니크 웨폰 변환
		AddMenu( MMI_SMELT_CHANGEUWEAPON );  // 얼터멋 웨폰 변환
		AddMenu( MMI_ATTRIBUTE );  // 속성제련 제거
		AddMenu( MMI_PIERCING );  // 피어싱
		AddMenu( MMI_SMELT_REMOVE_PIERCING );  // 피어싱 옵션 제거
		AddMenu( MMI_SMELT_REMOVE_JEWEL );  // 얼터멋웨폰 보석 제거
		AddMenu( MMI_SMELT_SAFETY_GENERAL );   // 안전제련(일반)
		AddMenu( MMI_SMELT_SAFETY_ACCESSORY );  // 안전제련(액세서리)
		AddMenu( MMI_SMELT_SAFETY_PIERCING );  // 안전제련(피어싱)
		AddMenu( MMI_SMELT_SAFETY_ELEMENT ); //안전제련(속성)
		AddMenu( MMI_SMELT_SAFETY_COSTUME ); // 안전제련(코스튬)
		AddMenu( MMI_SMELT_MIXCOSTUME ); // 코스튬 합성
		AddMenu( MMI_SMELT_MIXMATERIAL ); // 강화스크롤 합성

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000906
		);
		m_szDialog= "MaEw_Rutam.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000907
	);
}


MaEw_Raya
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE );
		AddVendorItem( 0, IK3_GENERAL_RANDOMOPTION_GEN, -1, 190, 190, 100 );
		AddVendorItem( 0, IK3_SYSTEMPET_RANDOMOPTION_GEN, -1, 190, 190, 100 );
		AddVendorItem( 0, IK3_STAT_DICE, -1, 200, 200, 999 );
		AddMenu( MMI_SMELT_EXTRACTION );  // 보석 추출
		AddMenu( MMI_SMELT_MIXJEWEL );  // 빛나는 오리칼쿰 생성
		AddMenu( MMI_SMELT_JEWEL );  // 얼터멋 웨폰 보석 합성
		AddMenu( MMI_LVREQDOWN_CANCEL );  // 착용 레벨 하락 취소
		AddMenu( MMI_SMELT_REMOVE_JEWEL_COSTUME ); // 코스튬 보석 제거
		AddMenu( MMI_SMELT_JEWEL_COSTUME ); // 코스튬 보석 합성
                AddMenu( MMI_BLESSING_CANCEL );  //여신의 축복 취소

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000908
		);
		m_szDialog= "MaEw_Raya.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000909
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000743
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000049
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000049
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000049
	);
}


MaEw_Harlie
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddMenu( MMI_VISIT_MYROOM )
		AddMenu( MMI_VISIT_FRIEND )

		AddVendorItem( 0, IK3_BED, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_SOFA, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_WARDROBE, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_CLOSET, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_TABLE, -1, 1, 30, 50 );
		AddVendorItem( 0, IK3_CABINET, -1, 1, 30, 50 );

 		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000910
		);
		m_szDialog= "MaEw_Harlie.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000911
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000772
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000773
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000774
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000775
	);
}


MaEw_Rodella
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GUILDHOUSE_CHARGE );	// 길드하우스 유지비
		AddMenu( MMI_GUILDHOUSE_SALE   );	// 길드하우스 구입
		AddMenu( MMI_GUILDHOUSE_ENTER   );	// 길드하우스 입장
		AddMenu( MMI_GUILDHOUSE_AUCTION01 ); // 길드하우스 중형 입찰
		SetImage
		(
		IDS_CHARACTER_INC_000912
		);
		m_szDialog= "MaEw_Rodella.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000913
	);
}



MaEw_Epie
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//AddMenu( MMI_EXCHANGE_WEAPONCARD );     
		//AddMenu( MMI_EXCHANGE_ARMORCARD );
		AddMenu( MMI_CARD_UPGRADE );
		AddMenuLang( LANG_PHP, MMI_EVENT_FITA )

                //SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000914
		);
		m_szDialog= "MaEw_Epie.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000915
	);
}


MaEw_Huri
{
	setting
	{
		
        AddMenu( MMI_BEAUTYSHOP_SKIN );
        AddMenu( MMI_BEAUTYSHOP );
		AddMenu(MMI_LOOKCHANGE);               
		SetImage
		(
		IDS_CHARACTER_INC_000916
		);
		m_szDialog= "MaEw_Huri.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000917
	);
}

MaEw_Gelga
{
	setting
	{
	
		SetOutput( true );

		AddMenu( MMI_BEAUTYSHOP );
		SetImage
		(
		IDS_CHARACTER_INC_000918
		);
		m_szDialog= "MaEw_Gelga.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000919
	);
}



MaEw_Ruoboru	//레드칩 상인 루오보루
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		SetVenderType(1);

		AddVenderItem2(0, 	II_CHR_FOO_COO_REMANTIS	);
		AddVenderItem2(0, 	II_GEN_FOO_CARBONARA	);
		AddVenderItem2(0, 	II_GEN_FOO_PENNE	);
		AddVenderItem2(0, 	II_GEN_FOO_LASAGNE	);
		AddVenderItem2(0, 	II_GEN_MAT_OPERCID	);
		AddVenderItem2(0, 	II_GEN_MAT_ORICHALCUM02	);
		AddVenderItem2(0, 	II_SYS_SYS_SCR_BOX_PIERCECARD_7	);
		AddVenderItem2(0, 	II_SYS_SYS_SCR_BOX_PIERCECARD_A	);
		AddVenderItem2(0, 	II_GEN_GEM_GEM_RISISGEM	);

		AddVenderItem2(1, 	II_ARM_LC_HARPYNESS_CAP_M	);
		AddVenderItem2(1, 	II_ARM_LC_HARPYNESS_CAP_F	);
		AddVenderItem2(1, 	II_ARM_LC_BIGFOOT_CAP_M	);
		AddVenderItem2(1, 	II_ARM_LC_BIGFOOT_CAP_F	);
		AddVenderItem2(1, 	II_ARM_LC_CLOCKWORK_CAP_M	);
		AddVenderItem2(1, 	II_ARM_LC_CLOCKWORK_CAP_F	);
		AddVenderItem2(1, 	II_ARM_LC_GPOTATO_CAP_M	);
		AddVenderItem2(1, 	II_ARM_LC_GPOTATO_CAP_F	);

		AddVenderItem2(2, 	II_SYS_VIS_LV2_STR_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_DEX_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_INT_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_STA_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_DMG_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_SPELLRATE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_CRIRATE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_BLOMELEE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_BLRANGE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_CRITICAL_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_CRIBONUS_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_SPEED_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_HITRATE_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_ATKSPEED_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_ATKPOWER_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_ADJDEF_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_ADDMAGIC_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_PARRY_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_HPMAX_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_KILLHP_01	);
		AddVenderItem2(2, 	II_SYS_VIS_LV2_MONSTERDMG_01	);

		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_ARIES	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_TAURUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_GEMINI	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_CANCER	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_LEO	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_VIRGO	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_LIBRA	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_SCORPIUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_SAGITTARIUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_CAPRICORNUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_AQUARIUS	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_PISCES	);
		AddVenderItem2(3, 	II_ARM_S_CLO_CLO_OPHIUCHUS	);

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000920
		);
		m_szDialog= "MaEw_Ruoboru.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000921
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001214
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_001215
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_001216
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_001217
	);

}

MaFl_July06   // 2014년 일본 칠석이벤트01 & 2017 추석 이벤트
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

	//	AddMenu( MMI_DIALOG );
	//	AddMenu( MMI_WEAPONBOX_EXCHANGE01 );
	//	AddMenu( MMI_ARMORBOX_EXCHANGE01 );
	//	AddMenu( MMI_ARMORBOX_EXCHANGE02 );
	//	AddMenu( MMI_EVENT_LUCKYBOX );
		AddMenu( MMI_NEWYEAR2022 );
	//	AddMenu( MMI_STAR_EVENT );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000794
		);
		m_szDialog= "MaFl_Alice.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000734
	);
}

MaFl_Matchmaker_TWN //월하노인
{
	setting
	{		
			
		AddMenu( MMI_EVENT_MATCHMAKER_FOR);
		SetOutput( false );
		SetImage
		(
		IDS_CHARACTER_INC_000922
		);
//		m_szDialog= "MaFl_Babario.txt";
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000923
	);
}

MaFl_Alice_PHP //어머니의 날
{
	setting
	{		
		AddMenu( MMI_EVENT_ALICE_PHP_FOR);
		SetOutput( false );
		SetImage
		(
		IDS_CHARACTER_INC_000924
		);
//		m_szDialog= "MaFl_Babario.txt";
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000925
	);
}

MaFl_Rotto_KOR //롯토
{
	setting
	{		
		AddMenu( MMI_EVENT_AROTTO_KOR);
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000926
		);
//		m_szDialog= "MaFl_Babario.txt";
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000927
	);
}

MaFl_Romina	// 미국 레벨업 엔피씨
{
	setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000928
		);
		m_szDialog= "MaFl_Romina.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000929
	);
}



MaEw_Cheirang  // 펫 테이머
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_PET_FOODMILL );
		AddMenu( MMI_PET_EGG01 );
		AddMenu( MMI_PET_RES );
		AddMenu( MMI_PET_RES01 );
                AddMenu( MMI_PET_AWAK_CANCEL );
                AddMenu( MMI_RENAME_CANCEL );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000930
		);
		m_szDialog= "MaEw_Cheirang.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000931
	);
}



MaEw_Karl
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_STORMB_F_CHANGE );	
		AddMenu( MMI_155_STORMB_M_CHANGE );
		
		SetImage
		(
		IDS_CHARACTER_INC_000932 
		);
		m_szDialog= "MaEw_Karl.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000933
	);
}


MaEw_Isilis
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_FLOR_F_CHANGE );	
		AddMenu( MMI_155_FLOR_M_CHANGE );	
		
		SetImage
		(
		IDS_CHARACTER_INC_000934 
		);
		m_szDialog= "MaEw_Isilis.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000935
	);
}



MaEw_Romain
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_MENT_F_CHANGE );	
		AddMenu( MMI_155_MENT_M_CHANGE );
		
		SetImage
		(
		IDS_CHARACTER_INC_000936 
		);
		m_szDialog= "MaEw_Romain.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000937
	);
}


MaEw_Branka
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_WINDL_F_CHANGE );	
		AddMenu( MMI_155_WINDL_M_CHANGE );
		
		SetImage
		(
		IDS_CHARACTER_INC_000940 
		);
		m_szDialog= "MaEw_Branka.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000941
	);
}


MaEw_Emblum
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_155_LORDK_F_CHANGE );	
		AddMenu( MMI_155_LORDK_M_CHANGE );	
		
		SetImage
		(
		IDS_CHARACTER_INC_000938 
		);
		m_szDialog= "MaEw_Emblum.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000939
	);
}



Pet_Seltpiyo //제련정령
{
	setting
	{
		AddMenu( MMI_SUMMON_SMELT );
		//AddMenu( MMI_BARUNA_ULTIMATETRANS );
		AddMenu( MMI_SUMMON_EXTRACTOPER  );
		AddMenu( MMI_SUMMON_MAKEOPER )
		AddMenu( MMI_SUMMON_UPGRADECID )
		AddMenu( MMI_SUMMON_MAKEOPERCID )
		AddMenu( MMI_SUMMON_PEARCING );
		AddMenu( MMI_BARUNA_ELEMENT_SMELT );
		AddMenu( MMI_BARUNA_WAKEUP );
		AddMenu( MMI_BARUNA_WAKEUP_CANCEL );
		AddMenu( MMI_SMELT_SAFETY_GENERAL_BARUNA );
		AddMenu( MMI_SMELT_SAFETY_PIERCING_BARUNA );
		AddMenu( MMI_SMELT_JEWEL_BARUNA );
		AddMenu( MMI_SMELT_REMOVE_PIERCING_BARUNA );
		AddMenu( MMI_SMELT_REMOVE_JEWEL_BARUNA );
		SetImage
		(
		IDS_CHARACTER_INC_000944 
		);
		m_szDialog= "Pet_Seltpiyo.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000945
	);
}


Pet_Seltpudi
{
	setting
	{
		AddMenu( MMI_SUMMON_SMELT );
		AddMenu( MMI_SUMMON_EXTRACTOPER  );
		AddMenu( MMI_SUMMON_MAKEOPER )
		AddMenu( MMI_SUMMON_UPGRADECID )
		AddMenu( MMI_SUMMON_MAKEOPERCID )
		AddMenu( MMI_SUMMON_PEARCING );
		AddMenu( MMI_BARUNA_ELEMENT_SMELT );
		AddMenu( MMI_BARUNA_WAKEUP );
		AddMenu( MMI_BARUNA_WAKEUP_CANCEL );
		AddMenu( MMI_SMELT_SAFETY_GENERAL_BARUNA );
		AddMenu( MMI_SMELT_SAFETY_PIERCING_BARUNA );
		AddMenu( MMI_SMELT_JEWEL_BARUNA );
		AddMenu( MMI_SMELT_REMOVE_PIERCING_BARUNA );
		AddMenu( MMI_SMELT_REMOVE_JEWEL_BARUNA );
		SetImage
		(
		IDS_CHARACTER_INC_000942 
		);
		m_szDialog= "Pet_Seltpudi.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000943
	);
}
Pet_Seltcobi
{
	setting
	{
		AddMenu( MMI_SUMMON_SMELT );
		AddMenu( MMI_SUMMON_EXTRACTOPER  );
		AddMenu( MMI_SUMMON_MAKEOPER )
		AddMenu( MMI_SUMMON_UPGRADECID )
		AddMenu( MMI_SUMMON_MAKEOPERCID )
		AddMenu( MMI_SUMMON_PEARCING );
		AddMenu( MMI_BARUNA_ELEMENT_SMELT );
		AddMenu( MMI_BARUNA_WAKEUP );
		AddMenu( MMI_BARUNA_WAKEUP_CANCEL );
		AddMenu( MMI_SMELT_SAFETY_GENERAL_BARUNA );
		AddMenu( MMI_SMELT_SAFETY_PIERCING_BARUNA );
		AddMenu( MMI_SMELT_JEWEL_BARUNA );
		AddMenu( MMI_SMELT_REMOVE_PIERCING_BARUNA );
		AddMenu( MMI_SMELT_REMOVE_JEWEL_BARUNA );
		SetImage
		(
		IDS_CHARACTER_INC_001016 
		);
		m_szDialog= "Pet_Seltpudi.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001017
	);
}
Pet_Seltpierce
{
	setting
	{
		AddMenu( MMI_SUMMON_SMELT );
		AddMenu( MMI_SUMMON_EXTRACTOPER  );
		AddMenu( MMI_SUMMON_MAKEOPER )
		AddMenu( MMI_SUMMON_UPGRADECID )
		AddMenu( MMI_SUMMON_MAKEOPERCID )
		AddMenu( MMI_SUMMON_PEARCING );
		AddMenu( MMI_BARUNA_ELEMENT_SMELT );
		AddMenu( MMI_BARUNA_WAKEUP );
		AddMenu( MMI_BARUNA_WAKEUP_CANCEL );
		AddMenu( MMI_SMELT_SAFETY_GENERAL_BARUNA );
		AddMenu( MMI_SMELT_SAFETY_PIERCING_BARUNA );
		AddMenu( MMI_SMELT_JEWEL_BARUNA );
		AddMenu( MMI_SMELT_REMOVE_PIERCING_BARUNA );
		AddMenu( MMI_SMELT_REMOVE_JEWEL_BARUNA );
		SetImage
		(
		IDS_CHARACTER_INC_001018 
		);
		m_szDialog= "Pet_Seltpudi.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001019
	);
}


MaEw_Mewrang
{
	setting
	{

		SetOutput( false );
		SetImage
		(
		IDS_CHARACTER_INC_000946 
		);
		m_szDialog= "MaEw_Mewrang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000947
	);
}


MaFl_Npcdemian
{
	setting
	{	
		AddMenu(MMI_KAWIBAWIBO );	
		SetOutput( false );
		
		

		SetImage
		(
			IDS_CHARACTER_INC_000950
		);
		m_szDialog= "MaFl_Demian.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000951
	);
}

MaFl_NpcKoni
{
	setting
	{	

		AddMenu(MMI_EVENT_TRADE_ASIA );
		SetOutput( false );
		SetImage
		(
		IDS_CHARACTER_INC_000952
		);
//		m_szDialog= "MaFl_Babario.txt";
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000953
	);
}

MaSa_LIGHT //라이트
{
	setting
	{

		AddMenu( MMI_DIALOG );
		
		SetOutput( false );

		SetImage
		(
		IDS_CHARACTER_INC_000954
		);
		m_szDialog= "MaSa_Light.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000955
	);
}

MaDa_DARK //다크
{
	setting
	{

		AddMenu( MMI_DIALOG );
		
		SetOutput( false );

		SetImage
		(
		IDS_CHARACTER_INC_000956
		);
		m_szDialog= "MaDa_Dark.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000957
	);
}

MaSa_GUILDHOUSESALEROA
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GUILDHOUSE_CHARGE );	// 길드하우스 유지비
		AddMenu( MMI_GUILDHOUSE_SALE   );	// 길드하우스 구입
		AddMenu( MMI_GUILDHOUSE_ENTER   );	// 길드하우스 입장
		AddMenu( MMI_GUILDHOUSE_AUCTION01 ); // 길드하우스 중형 입찰
		SetImage
		(
		IDS_CHARACTER_INC_000834
		);
		m_szDialog= "MaSa_Roa.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000835
	);
}
MaEw_GUILDHOUSESALETROY
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_GUILDHOUSE_CHARGE );	// 길드하우스 유지비
		AddMenu( MMI_GUILDHOUSE_SALE   );	// 길드하우스 구입
		AddMenu( MMI_GUILDHOUSE_ENTER   );	// 길드하우스 입장
		AddMenu( MMI_GUILDHOUSE_AUCTION01 ); // 길드하우스 중형 입찰
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_000834
		);
		m_szDialog= "MaEw_Troy.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000835
	);
}


MaFl_GUILDHOUSDOOR_01  //호숫가의 아늑한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}

MaFl_GUILDHOUSDOOR_02 //광장 앞의 권위있는 집 
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}

MaFl_GUILDHOUSDOOR_03 //나무 앞 그늘 진 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaFl_GUILDHOUSDOOR_04 //풍차가 보이는 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaFl_GUILDHOUSDOOR_05 //소외 받는 외딴 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_01 //세인트 홀 갑부 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_02 //잡화점 옆 시끌벅적한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_03 //갑부집 옆 재벌 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_04 //후미진 곳의 누추한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_05 //구석에 짱박힌 조용한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_06 //의뢰소 옆 평화로운 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_07 //아담하고 아늑한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_08 //리시스의 가호가 함께하는 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaSa_GUILDHOUSDOOR_09 //공원 앞의 한가한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaEw_GUILDHOUSDOOR_01 //빵 굽는 냄새가 풍기는 화목한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaEw_GUILDHOUSDOOR_02 //설렘이 가득한 미소의 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}


MaEw_GUILDHOUSDOOR_03 //풀피리 소리가 들리는 평화로운 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_ENTER_DOOR   );	// 중형 길드하우스 입장
		SetImage
		(
		IDS_CHARACTER_INC_000958
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000959
	);
}

MaFl_GUILDHOUSNOTICE_01  //호숫가의 아늑한 집
{
	setting
	{

		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}

MaFl_GUILDHOUSNOTICE_02 //광장 앞의 권위있는 집 
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}

MaFl_GUILDHOUSNOTICE_03 //나무 앞 그늘 진 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaFl_GUILDHOUSNOTICE_04 //풍차가 보이는 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaFl_GUILDHOUSNOTICE_05 //소외 받는 외딴 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_01 //세인트 홀 갑부 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_02 //잡화점 옆 시끌벅적한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_03 //갑부집 옆 재벌 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_04 //후미진 곳의 누추한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_05 //구석에 짱박힌 조용한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_06 //의뢰소 옆 평화로운 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_07 //아담하고 아늑한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_08 //리시스의 가호가 함께하는 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaSa_GUILDHOUSNOTICE_09 //공원 앞의 한가한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaEw_GUILDHOUSNOTICE_01 //빵 굽는 냄새가 풍기는 화목한 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaEw_GUILDHOUSNOTICE_02 //설렘이 가득한 미소의 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}


MaEw_GUILDHOUSNOTICE_03 //풀피리 소리가 들리는 평화로운 집
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_NOTICE   );	// 중형 길드하우스 표지판 열람
		SetImage
		(
		IDS_CHARACTER_INC_000964
		);
		//m_szDialog= "MaFl_guildhousesale.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000965
	);
}

MaFl_Helper_ver13 //이벤트 버프 도우미 버프파앙
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NPC_BUFF );
		SetOutput( false );	
//		( SKILL ID, 스킬레벨, 가능한 플레이어 최소, 최대 레벨, 지속시간(ms) )
		SetBuffSkill( SI_ASS_HEAL_PATIENCE,	10, 60, 140, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CANNONBALL,	10, 60, 140, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_MENTALSIGN,	10, 60, 140, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HEAPUP, 	10, 60, 140, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_BEEFUP,	10, 60, 140, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_ACCURACY,	10, 60, 140, 3600000 );
		SetImage
		(
			IDS_CHARACTER_INC_000966
		);
		m_szDialog= "MaFl_Helper.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000967
	);
}

NPC_GUILDHOUSDOOR
{
	setting
	{
		AddMenu( MMI_GUILDHOUSE_OUT );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000768
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000769
	);
}



MaFl_Romero //할로윈 이벤트 로메로
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
		
		SetImage
		(
		IDS_CHARACTER_INC_000960
		);
		m_szDialog= "MaFl_Romero.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000961
	);
}

MaFl_Frankenstein  //할로윈 이벤트 닥터 프랑켄슈타인
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );

		SetImage
		(
		IDS_CHARACTER_INC_000962
		);
		m_szDialog= "MaFl_Frankenstein.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000963
	);
}

NPC_BROOKS  //브룩스
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		AddMenu( MMI_ZOMBIES_CHANGE1 );
		//AddMenu( MMI_ZOMBIES_CHANGE2 );
		//AddMenu( MMI_ZOMBIES_CHANGE3 );
		//AddMenu( MMI_ZOMBIES_CHANGE4 );	
				
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
			
		SetImage
		(
			IDS_CHARACTER_INC_000968
		);
		m_szDialog= "MaFl_Brooks.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000969
	);
}

NPC_ATMA  //ATMA
{
	setting
	{
		AddMenu( MMI_DIALOG );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	

		//SetMusic();
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000970
		);
		m_szDialog= "MaFl_Atma.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000971
	);
}

NPC_CHANCE  //일본 교환 NPC
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		//SetMusic();
		AddMenu( MMI_JAP_CHANGE );
		
		SetImage
		(
			IDS_CHARACTER_INC_000972
		);
		m_szDialog= "MaFl_Chance.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000973
	);
}

MaEw_Rukas						//17차 시나리오 NPC 루카스
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		 IDS_CHARACTER_INC_000976
		);
		m_szDialog= "MaEw_Rukas.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000977
	);
}

MaEw_Pinanoco					//17차 시나리오 NPC 피나노코
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_BCHARM, -1, 20, 20, 50 );
		AddVendorItem( 0, IK3_RCHARM, -1, 20, 20, 50 );
		AddVendorItem( 0, IK3_ARROW, -1, 5, 5, 50 );
		AddVendorItem( 1, IK3_REFRESHER, -1, 1, 5, 50 );
		AddVendorItem( 1, IK3_DRINK, -1, 1, 5, 50 );
		AddVendorItem( 2, IK3_CIDMIX, -1, 50, 50, 50 );
		AddVendorItem( 2, IK3_OPERMIX, -1, 50, 50, 50 );
		AddVendorItem( 2, IK3_MEAL, -1, 50, 50, 50 );
		AddVendorItem( 3, IK3_PILL, -1, 1, 3, 50 );
		m_nStructure= SRT_GENERAL;
		SetImage
		(
		IDS_CHARACTER_INC_000978
		);
		m_szDialog= "MaEw_Pinanoco.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000979
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_000948
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000263
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000949
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000261
	);
}

NPC_Jacklin_Pott  //유럽 홀덤 이벤트
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		AddMenu( MMI_HOLDEMEVENT01 );
		AddMenu( MMI_HOLDEMEVENT02 );
		AddMenu( MMI_HOLDEMEVENT03 );
		AddMenu( MMI_HOLDEMEVENT04 );
		//AddMenu( MMI_HOLDEMEVENT05 );
		
		//SetMusic();
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_PHP );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_USA );
	
		SetImage
		(
			IDS_CHARACTER_INC_000974
		);
		m_szDialog= "masa_jacklin_pott.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000975
	);
}
MaEw_Raundas					//17차 시나리오 NPC 라운다스
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000980
		);
		m_szDialog= "MaEw_Raundas.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000981
	);
}
MaEw_Idelruna					//17차 시나리오 NPC 아이델루나
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000984
		);
		m_szDialog= "MaEw_Idelruna.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000985
	);
}
MaEw_Gigaka					//17차 시나리오 NPC 지자카
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000986
		);
		m_szDialog= "MaEw_Gigaka.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000987
	);
}


//1차 전직 훈련 교관

MaFl_Zandark					
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000992
		);
		m_szDialog= "MaFl_Zandark.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000993
	);
}


MaFl_Asis					
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000994
		);
		m_szDialog= "MaFl_Asis.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000995
	);
}



MaFl_Ssunder					
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000996
		);
		m_szDialog= "MaFl_Ssunder.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000997
	);
}



MaFl_Masics					
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_000998
		);
		m_szDialog= "MaFl_Masics.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000999
	);
}

MaFl_Ringda					
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_001000
		);
		m_szDialog= "MaFl_Ringda.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001001
	);
}

MaFl_Ria					
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_001002
		);
		m_szDialog= "MaFl_Ria.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001003
	);
}


MaFl_Ruks					
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_001004
		);
		m_szDialog= "MaFl_Ruks.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001005
	);
}


MaFl_Pire					
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetImage
		(
		IDS_CHARACTER_INC_001006
		);
		m_szDialog= "MaFl_Pire.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001007
	);
}


MaFl_KAWIBAWIBO04  //국내 가위바위보 이벤트 NPC 톱돌이
{
	setting
	{
		AddMenu( MMI_KAWIBAWIBO );
		//SetMusic();
		
		SetOutput( false );
		
		SetImage
		(
			IDS_CHARACTER_INC_000982
		);
		m_szDialog= "MaFl_KAWIBAWIBO04.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000983
	);
}
NPC_CHRISTMASRUBI  //크리스마스 NPC 루비
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_CHRISTMAS_EVENT_04_2014 );
		AddMenu( MMI_CHRISTFAIRY );
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
	
		//SetMusic();
		
		SetImage
		(
			IDS_CHARACTER_INC_000988
		);
		m_szDialog= "masa_christmasrubi.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000989
	);
}
NPC_CHRISTMASSNOW  //크리스마스 눈사람 NPC 스노우맨
{
	setting
	{
		//AddMenu( MMI_DIALOG );
		AddMenu( MMI_CHRISTMAS_SNOW_GOLD );
		AddMenu( MMI_TRADE );
		SetIgnorePurchaseTax(); 
		AddVendorItem( 0, IK3_ULTIMATE, -1, 209, 209, 50 );

		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
	
		//SetMusic();
		
		SetImage
		(
			IDS_CHARACTER_INC_000990
		);
		m_szDialog= "";
		//m_szDialog= "MaDa_christmassnow.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000991
	);
AddVendorSlot( 0,
	IDS_CHARACTER_INC_001190
	);
}
NPC_SANTACLAUS // 2010년 국내 크리스마스 NPC
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		SetLang( LANG_KOR );
		SetLang( LANG_USA );
		SetLang( LANG_JAP );
		SetLang( LANG_THA );
		SetLang( LANG_TWN );
		SetLang( LANG_GER );
		SetLang( LANG_FRE );
		SetLang( LANG_PHP );

		
		SetImage
		(
		IDS_CHARACTER_INC_001008
		);
		m_szDialog= "MaFl_Santa01.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001009
	);
}

MAFL_COLONPC // 콜롯세움 입장 NPC
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_COLOSSEUM_COLOENTER01 ); // 콜롯세움 입장
		AddMenu( MMI_COLOSSEUM_COLOENTER02 ); // 랭킹
				
		
		
		SetImage
		(
		IDS_CHARACTER_INC_001010
		);
		m_szDialog= "MaFl_ColoNpc.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001011
	);
}
NPC_CHRISTMASRUBI01  //크리스마스 NPC 루비 교환
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		AddMenu( MMI_CHRISTMASFAIRY01 );
		AddMenu( MMI_CHRISTMASFAIRY02 );
		AddMenu( MMI_CHRISTMASFAIRY03 );
		AddMenu( MMI_CHRISTMASFAIRY04 );
		AddMenu( MMI_CHRISTMASFAIRY05 );
		
		SetOutput( false );
	
		//SetMusic();
		
		SetImage
		(
			IDS_CHARACTER_INC_000988
		);
		m_szDialog= "masa_christmasrubi.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_000989
	);
}

NPC_FLYFFKIMPD // 감독님 NPC
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_001012
		);
		m_szDialog= "NPC_FLYFFKIMPD.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001013
	);
}
MaSa_SELIA_EVENT
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		//SetLang( LANG_TWN );
		
		SetImage
		(
			IDS_CHARACTER_INC_001014
		);
		m_szDialog= "MaSa_Karin_EVENT.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001015
	);
}

Mafl_CostumeNerupa // 의상전문가 네루파 - 개발 중
{
	setting
	{
		AddMenu( MMI_DIALOG );
	
		AddMenu( MMI_COSTUMEMIX01 );	
		AddMenu( MMI_SEAKINGLOOKCHANGEMENU );		
		AddMenu( MMI_SEAKINGMASKCHANGEMENU );
		AddMenu( MMI_SEAKINGMASKCHANGEMENU_1 );
		
		SetImage
		(
		IDS_CHARACTER_INC_001020
		);
		m_szDialog= "mafl_costumenerupa.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001021
	);
}

MaFl_Angel //화이트데이 이벤트 엔제
{
	setting
	{
		AddMenu( MMI_DIALOG );	
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
		
		SetImage
		(
		IDS_CHARACTER_INC_001022
		);
		m_szDialog= "mafl_angel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001023
	);
}
MaFl_Devil //화이트데이 이벤트 데비
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
				
		SetImage
		(
		IDS_CHARACTER_INC_001024
		);
		m_szDialog= "mafl_devil.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001025
	);
}
MaFl_DONATION // 협동기부 NPC
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_DONATION );
		AddMenu( MMI_DONATION_RANK );
			
		SetImage
		(
		IDS_CHARACTER_INC_001026
		);
		m_szDialog= "mafl_donation.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001027
	);
}

MaFl_BONGBO //화이트데이 이벤트 봉보야주
{
	setting
	{
		AddMenu( MMI_WHITEDAY_EXCHANGE01 );
	//	AddMenu( MMI_WHITEDAY_EXCHANGE02 );
	//	AddMenu( MMI_WHITEDAY_EXCHANGE03 );
	//	AddMenu( MMI_WHITEDAY_EXCHANGE04 );	
		
		AddMenu( MMI_DIALOG );	
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_SPA );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_HK );
	//	SetLang( LANG_POR );
	//	SetLang( LANG_RUS );
	//	SetLang( LANG_PHP );
	//	SetLang( LANG_ID );				
		
		
								
		SetImage
		(
		IDS_CHARACTER_INC_001028
		);
		m_szDialog= "mafl_bongbo.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001029
	);
}

MaFl_STAKE
{
	setting
	{
		AddMenu( MMI_FIRSEED2011 );		
		AddMenu( MMI_PEARSEED2011 );
		AddMenu( MMI_PINESEED2011 );
		AddMenu( MMI_PERSIMSEED2011 );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_001030
		);
		m_szDialog= "mafl_stake.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001031
	);

}

MaFl_JAKGUI
{
	setting
	{
//		AddMenu( MMI_RIVERCARD2011 );		
//		AddMenu( MMI_FLAMECARD2011 );
//		AddMenu( MMI_DESERTCARD2011 );
//		AddMenu( MMI_GENERATERCARD2011 );
//		AddMenu( MMI_CYCLONECARD2011 );
		SetOutput( false );

		AddMenu( MMI_BEHEMOTHSMELTEVENT_TWOSWORD );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_TWOAXE );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_ONESWORD );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_ONEAXE );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_BOW );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_YOYO );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_KNUCKLE );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_STICK );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_WAND );
		AddMenu( MMI_BEHEMOTHSMELTEVENT_STAFF );

//		SetLang( LANG_KOR );
//		SetLang( LANG_USA );
//		SetLang( LANG_JAP );
//		SetLang( LANG_PHP );
//		SetLang( LANG_THA );
//		SetLang( LANG_SPA );
//		SetLang( LANG_TWN );
//		SetLang( LANG_RUS );		
//		SetLang( LANG_POR );		
	
		
		SetImage
		(
		IDS_CHARACTER_INC_001032
		);
		m_szDialog= "mafl_jakgui.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001033
	);

}

MaFl_RYAR
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_001034
		);
		m_szDialog= "mafl_ryar.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001035
	);

}

MaFl_JULIAEVENT
{
	setting
	{
		AddMenu( MMI_DIALOG );	
		
			SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_001036
		);
		m_szDialog= "mafl_angel.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001037
	);
}

MaDa_OLLIENEVENT
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
			SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_001038
		);
		m_szDialog= "mafl_devil.txt";
	}
	SetName
	(
	IDS_CHARACTER_INC_001039
	);
}

MaFl_GONI
{
	setting
	{
		AddMenu( MMI_KAWIBAWIBO );
		
		SetOutput( false );		
//		SetLang( LANG_KOR );		
		
		SetImage
		(
			IDS_CHARACTER_INC_001040
		);
		m_szDialog= "mafl_goni.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001041
	);
	
}

MaFl_Festival
{
	setting
	{
		AddMenu( MMI_EXCHANGEBLOSSOM );
		
		SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001042
		);
		m_szDialog= "mafl_festival.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001043
	);
	
}

MASP_SANPRES
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001046
		);
		m_szDialog= "masp_sanpres.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001047
	);
	
}
MAHE_RAELRA
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001048
		);
		m_szDialog= "mahe_raelra.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001049
	);
	
}

MASP_SANCHERCO
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001050
		);
		m_szDialog= "masp_sancherco.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001051
	);
	
}
MAHE_RAILA
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001052
		);
		m_szDialog= "mahe_raila.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001053
	);
	
}


MaFl_Flame
{
	setting
	{
		AddMenu( MMI_DIALOG );
									
		SetImage
		(
			IDS_CHARACTER_INC_001054
		);
		m_szDialog= "mafl_flame.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001055
	);
	
}


MaFl_Flame02
{
	setting
	{
		AddMenu( MMI_DIALOG );
									
		SetImage
		(
			IDS_CHARACTER_INC_001056
		);
		m_szDialog= "mafl_flame.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001057
	);
	
}



MASP_TOMAS
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001058
		);
		m_szDialog= "masp_tomas.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001059
	);
	
}

MAHE_REO
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001060
		);
		m_szDialog= "mahe_reo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001061
	);
	
}

MASP_SMITH
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001062
		);
		m_szDialog= "masp_smith.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001063
	);
	
}

MAHE_RIO
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001064
		);
		m_szDialog= "mahe_rio.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001065
	);
	
}

MaFl_REONAN
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_STRBARUNACHANGE );
		AddMenu( MMI_INTBARUNACHANGE );
		AddMenu( MMI_DEXBARUNACHANGE );
		AddMenu( MMI_STABARUNACHANGE );
		AddMenu( MMI_SUNGLASSCHANGE );
		
		SetOutput( true );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001066
		);
		m_szDialog= "mafl_reonan.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001067
	);
	
}

MaFl_NERCO
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001068
		);
		m_szDialog= "mafl_nerco.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001069
	);
	
}

MaFl_HAEL
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001070
		);
		m_szDialog= "mafl_hael.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001071
	);
	
}

MaSa_LUZINA
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_000164
		);
		m_szDialog= "masa_luzina.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001115
	);
	
}

MaSa_NERCHA
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_000798
		);
		m_szDialog= "masa_nercha.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001117
	);
	
}

MaFl_HENDEL
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001072
		);
		m_szDialog= "mafl_hendel.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001073
	);
	
}

MaFl_ZORO
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001074
		);
		m_szDialog= "mafl_zoro.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001075
	);
	
}

MaFl_ELLAIN
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001076
		);
		m_szDialog= "mafl_ellain.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001077
	);
	
}

MaFl_AINHER
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001078
		);
		m_szDialog= "mafl_ainher.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001079
	);
	
}

MaFl_REODOS
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001080
		);
		m_szDialog= "mafl_reodos.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001081
	);
	
}


MaFl_FWCENTER
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_EVENTARENA_ENTER );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001084
		);
		m_szDialog= "mafl_fwcenter.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001085
	);
	
}

MaFl_SURY
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001082
		);
		m_szDialog= "mafl_sury.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001083
	);
	
}
MaFl_DONAKIT
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_CLO_MAS_WIG07BL, II_ARM_F_CHR_NINJA01SUIT, II_ARM_F_CHR_COOK01GLOVES, II_ARM_F_CLO_CHINA01SHOES, II_ARM_S_CLO_MAS_FASHIONGLASS01 );
		SetFigure( MI_FEMALE, 0, 0xffffaa88, 0);		
		SetOutput( false );		

//		SetLang( LANG_HK );
		
		
						
		SetImage
		(
			IDS_CHARACTER_INC_001086
		);
		m_szDialog= "mafl_bongbo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001087
	);
	
}
MaFl_PAPATE
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetEquip( II_ARM_F_CLO_MAS_WIG09S, II_ARM_F_CHR_DRESSGIRL01SUIT, II_ARM_F_CHR_DRESSGIRL01GLOVES, II_ARM_F_CHR_MARTIALART01SHOES, II_ARM_S_CLO_MAS_MINIGLASS02 );
		SetFigure( MI_FEMALE, 0, 0xffffaa88, 0);	
		SetOutput( false );		

//		SetLang( LANG_HK );
						
		SetImage
		(
			IDS_CHARACTER_INC_001088
		);
		m_szDialog= "mafl_bongbo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001089
	);
	
}
MaFl_CARAPUCHICKS
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );		

//		SetLang( LANG_HK );
						
		SetImage
		(
			IDS_CHARACTER_INC_001090
		);
		m_szDialog= "mafl_bongbo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001091
	);
	
}
MaFl_PATOU
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );		

//		SetLang( LANG_HK );
		
				
		SetImage
		(
			IDS_CHARACTER_INC_001092
		);
		m_szDialog= "mafl_bongbo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001093
	);
	
}
MaFl_BOBOCHU01
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );		

//		SetLang( LANG_HK );
		
				
		SetImage
		(
			IDS_CHARACTER_INC_001094
		);
		m_szDialog= "mafl_stake.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001095
	);
	
}
MaFl_BOBOCHU02
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );		

//		SetLang( LANG_HK );
		
				
		SetImage
		(
			IDS_CHARACTER_INC_001096
		);
		m_szDialog= "mafl_stake.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001097
	);
	
}
MaFl_BOBOCHU03
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );		

//		SetLang( LANG_HK );
		
				
		SetImage
		(
			IDS_CHARACTER_INC_001098
		);
		m_szDialog= "mafl_stake.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001099
	);
	
}
MaFl_BOBOCHU04
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );		

//		SetLang( LANG_HK );
				
		SetImage
		(
			IDS_CHARACTER_INC_001110
		);
		m_szDialog= "mafl_stake.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001111
	);
	
}

MaFl_OLDCHAMPION	// [FWC 콜로세움 증표 교환 NPC] 콜로세움 챔피언
{
	setting
	{
		SetOutput( true );
		AddMenu( MMI_DIALOG );
		//AddMenu( MMI_EXCHANGEBLOSSOM );
		AddMenu( MMI_COLOSSEUM_REWARD_WEAPON_1 );
		AddMenu( MMI_COLOSSEUM_REWARD_WEAPON_2 );
		AddMenu( MMI_COLOSSEUM_REWARD_WEAPON_3 );
		AddMenu( MMI_COLOSSEUM_REWARD_MIX );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001112
		);
		m_szDialog= "MaFl_Romina.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001113
	);
}
MaFl_RETURNSUPDATE//리턴즈 업데이트 기념품 상인
{

setting
	{
		SetOutput( false );
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_CYCLONECARD2011 );
		
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001118
		);
		m_szDialog= "mafl_jakgui.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001119
	);

}

MaFl_RETURNSCOUPON //[18차 쿠폰 NPC] 리턴즈
{
	setting
	{		
		AddMenu( MMI_EVENT_AROTTO_KOR);
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_001120
		);
//		m_szDialog= "MaFl_Babario.txt";
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001121
	);
}

DuDk_Drico
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001122
		);
		m_szDialog= "DuDk_Drico.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001123
	);
	
}
MaFl_PENDEKAR				//인도네시아 독립기념일 이벤트
{
	setting
	{		
		//AddMenu( MMI_INDNATIONALFALGEXCHANGE );
		
		SetOutput( false );		
		
		SetImage
		(
		IDS_CHARACTER_INC_001124
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001125
	);
}

MaFl_Shain		//시장 이동 NPC
{
	setting
	{
		AddMenu_Teleport( MMI_MARKETJOIN, WI_WORLD_MARKET, 736, 825 );				
		SetForceMenu();
		SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001126
		);
		m_szDialog= "mafl_shain.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001127
	);
	
}

MaFl_Rangpang		//거래 중개인 NPC
{
	setting
	{
		AddMenu( MMI_MARKET_TRADE );
		
		SetOutput( true );	
				
		SetImage
		(
			IDS_CHARACTER_INC_001128
		);
		m_szDialog= "mafl_rangpang.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001129
	);
	
}

MaFl_Poneang
{
	setting
	{
		AddMenu( MMI_MARKET_TRADE );
		
		SetOutput( true );
				
		SetImage
		(
			IDS_CHARACTER_INC_001130
		);
		m_szDialog= "mafl_poneang.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001131
	);
	
}

MaFl_Reong
{
	setting
	{
		AddMenu( MMI_MARKET_TRADE );
		
		SetOutput( true );
				
		SetImage
		(
			IDS_CHARACTER_INC_001132
		);
		m_szDialog= "mafl_reong.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001133
	);
	
}

MaFl_Tamtam
{
	setting
	{
		AddMenu( MMI_MARKET_TRADE );
		
		SetOutput( true );
				
		SetImage
		(
			IDS_CHARACTER_INC_001134
		);
		m_szDialog= "mafl_tamtam.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001135
	);
	
}

MaFl_Ranggo
{
	setting
	{
		AddMenu( MMI_MARKET_TRADE );
		
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001136
		);
		m_szDialog= "mafl_ranggo.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001137
	);
	
}

MaFl_Toto
{
	setting
	{
		AddMenu( MMI_MARKET_TRADE );
		
		SetOutput( true );
				
		SetImage
		(
			IDS_CHARACTER_INC_001138
		);
		m_szDialog= "mafl_toto.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001139
	);
	
}

MaFl_Sebrance		//페린 교환 NPC
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );

		SetImage
		(
			IDS_CHARACTER_INC_001140
		);
		m_szDialog= "mafl_Sebrance.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001141
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);	

}

MaFl_Donjobanni
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );

		SetImage
		(
			IDS_CHARACTER_INC_001142
		);
		m_szDialog= "mafl_donjobanni.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001143
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);	

}

MaFl_Mordolrin
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001144
		);
		m_szDialog= "mafl_mordolrin.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001145
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);	

}

MaFl_Jarcoba
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );	
				
		SetImage
		(
			IDS_CHARACTER_INC_001146
		);
		m_szDialog= "mafl_jarcoba.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001147
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);	

}

MaFl_Moneyjoba
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );

		SetImage
		(
			IDS_CHARACTER_INC_001148
		);
		m_szDialog= "mafl_moneyjoba.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001149
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);	

}

MaFl_Givemoney
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_BANKING );
		AddMenu( MMI_GUILDBANKING );
		AddMenu( MMI_TRADE  );
 		AddVendorItem( 0, IK3_SCROLL, -1, 150, 150, 1 );

		SetImage
		(
			IDS_CHARACTER_INC_001150
		);
		m_szDialog= "mafl_givemoney.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001151
	);
	AddVendorSlot( 0,
        IDS_CHARACTER_INC_000702
	);	

}
MaFl_HANGAWI				//[축제담당자] 한가위
{
	setting
	{		
		AddMenu( MMI_HANGAWI_TRADE );
		//SetLang( LANG_KOR );
		SetOutput( false );		
		
		SetImage
		(
		IDS_CHARACTER_INC_001152
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001153
	);
}

MaFl_TWOMZNPC				//대만 5주년 기념 교환 NPC
{
	setting
	{		
			
		//AddMenu( MMI_TWBOXTRADE01 );
		AddMenu( MMI_TWBOXTRADE );
		
		SetOutput( false );
		
		SetImage
		(
		IDS_CHARACTER_INC_001154
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001155
	);
}

MaFl_MAPLE			//가을이벤트 낙엽교환 NPC
{
	setting
	{	
		AddMenu( MMI_MAPLE_TRADE );
		//SetLang( LANG_KOR );
		SetOutput( false );	

		SetImage
		(
		IDS_CHARACTER_INC_001156
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001157
	);
}

MaFl_TIFA			//일본 유카타 교환 NPC
{
	setting
	{	
		//AddMenu( MMI_DIALOG );
		
	//	SetLang( LANG_JAP );
		SetOutput( false );		

		SetImage
		(
		IDS_CHARACTER_INC_001158
		);
		m_szDialog= "mafl_devil.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001159
	);
}

MaFl_SNAKEDAK
{
	setting
	{	
		AddMenu( MMI_DIALOG );
//		SetLang( LANG_KOR );
		SetOutput( false );					

		SetImage
		(
		IDS_CHARACTER_INC_001160
		);
		m_szDialog= "mafl_snakedak.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001161
	);
}

MaFl_RON
{
	setting
	{	
	//	AddMenu( MMI_DIALOG );

		AddMenu( MMI_TWOHANDEDWEAPONMERGE );
		AddMenu( MMI_TWOHANDEDWEAPONMERGE_CANCEL );	

		SetImage
		(
		IDS_CHARACTER_INC_001162
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001163
	);
}

MaFl_MEWRANG
{
	setting
	{	
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );

		SetImage
		(
		IDS_CHARACTER_INC_001164
		);
		m_szDialog= "MaEw_Mewrang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001165
	);
}

MaFl_SANTA2011//선물상자 교환 산타
{
	setting
	{
		//AddMenu( MMI_DIALOG );
		AddMenu( MMI_SANTA );
		//AddMenu( MMI_GOLDAPPLE );
		
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );

		SetImage
		(
		IDS_CHARACTER_INC_000361
		);
		m_szDialog= "";
		//m_szDialog= "MaFl_Santa01.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_000362
	);
}

MaFl_SANTA2011SECOND
{
	setting
	{
		AddMenu( MMI_CHRISTMASENCHANTEVENTMENU );		

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_CHI );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_SPA );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_HK );
	//	SetLang( LANG_POR );
	//	SetLang( LANG_RUS );
	//	SetLang( LANG_PHP );
	//	SetLang( LANG_ID );
		
			
		SetImage
		(
		IDS_CHARACTER_INC_001166
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001167
	);
}


MaFl_ANGEL2011 // 국내 크리스마스 연탄 이벤트
{
	setting
	{
		SetOutput( false );

	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_CHI );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_SPA );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_HK );
	//	SetLang( LANG_POR );
	//	SetLang( LANG_RUS );
	//	SetLang( LANG_PHP );
	//	SetLang( LANG_ID );
	
		SetImage
		(
		IDS_CHARACTER_INC_001168
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001169
	);
}

MaMa_SHARON		//시장 내부 마을 이동 NPC
{
	setting
	{
		AddMenu_Teleport( MMI_MARKETEXIT, WI_WORLD_MADRIGAL, 7159, 3259 );
		SetForceMenu();
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001170
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001171
	);
	
}

MaFl_2012HAPPYMONEY		//2012해피머니 교환원
{
	setting
	{
		AddMenu( MMI_EVENT_2012HAPPYMONEYMENU );		

		SetOutput( false );
	//	SetLang( LANG_USA );		
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_KOR );
		

		SetImage
		(
		IDS_CHARACTER_INC_001172
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001173
	);
}

MaFl_2012DICEDEALER		//2012주사위 이벤트 npc
{
	setting
	{
		AddMenu( MMI_FIVESYSTEM );
		
		SetOutput( false );

		SetImage
		(
                IDS_CHARACTER_INC_001174
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001175
	);
}

MaFl_WONMIIN		//국내 해품달 이벤트
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
		//SetLang( LANG_KOR );

		SetImage
		(
                IDS_CHARACTER_INC_001176
		);
		m_szDialog= "mafl_wonmiin.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001177
	);
}

MaFl_COUPONPANG		//쿠폰 팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_FLYFFPIECE_CHANGE );
		AddMenu( MMI_FLYFFCOUPONSHOP );

		SetOutput( true );

	//	SetLang( LANG_KOR );
		SetLang( LANG_USA );
		SetLang( LANG_JAP );
	//	SetLang( LANG_CHI );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
		SetLang( LANG_GER );
	//	SetLang( LANG_SPA );
		SetLang( LANG_FRE );
	//	SetLang( LANG_HK );
	//	SetLang( LANG_POR );
	//	SetLang( LANG_RUS );
	//	SetLang( LANG_PHP );
	//	SetLang( LANG_ID );

		SetImage
		(
                IDS_CHARACTER_INC_001178
		);
		m_szDialog= "mafl_couponpang.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001179
	);
}

mafl_musichandael //뮤직페스티벌 핸델
{
	setting
	{
		//AddMenu( MMI_DIALOG );
		AddMenu( MMI_MUSICFESTIVALETC );
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
		SetImage
		(
                IDS_CHARACTER_INC_001180
		);
		m_szDialog= "";
		//m_szDialog= "mafl_musichandael.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001181
	);
}

mafl_musicflami //뮤직페스티벌 플라미
{
	setting
	{
		AddMenu( MMI_MUSICFESTIVALGUITAR );
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
		SetImage
		(
                IDS_CHARACTER_INC_001182
		);
		m_szDialog= "mafl_musicflami.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001183
	);
}
mafl_schnookum //미국 길드전 보상 교환 npc
{
	setting
	{
		AddMenu( MMI_DIALOG );
	  AddMenu( MMI_ENGGUILDEVENTARMOR );
 	  AddMenu( MMI_ENGGUILDEVENTWEA );
 	  AddMenu( MMI_ENGGUILDEVENTGCHIP );
	  	  	  	  
	//	SetOutput( false );
	//	SetLang( LANG_KOR );
		SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_CHI );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
		SetLang( LANG_SPA );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_HK );
		SetLang( LANG_POR );
	//	SetLang( LANG_RUS );
		SetLang( LANG_PHP );
	//	SetLang( LANG_ID );

		SetImage
		(
                IDS_CHARACTER_INC_001184
		);
		m_szDialog= "mafl_schnookum.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001185
	);
}
mafl_summerwoman //해외 제련 이벤트(12.07.31 ~ 12.09.25) NPC
{
	setting
	{
		AddMenu( MMI_DIALOG );
	  AddMenu( MMI_SUMMERENCHANTEVENTMENU );
	  	  	  	  
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_CHI );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_SPA );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_HK );
	//	SetLang( LANG_POR );
	//	SetLang( LANG_RUS );
	//	SetLang( LANG_PHP );
	//	SetLang( LANG_ID );

		SetImage
		(
                IDS_CHARACTER_INC_001186
		);
		m_szDialog= "mafl_summerwoman.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001187
	);
}

Mafl_Goobli
{
	setting
	{
		
		AddMenu( MMI_TRADE );
		AddVendorItem( 0, IK3_ULTIMATE, -1, 201, 201, 50 );
		SetImage
		(
			IDS_CHARACTER_INC_001188
		);
		m_szDialog= "MaFl_Door.txt";
	}
		SetOutput( false );
		//SetLang( LANG_USA );
		//SetLang( LANG_SPA );
	
	SetName
	(
		IDS_CHARACTER_INC_001189
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001190
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000785
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000786
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000787
	);
}


mafl_CANDYCAIN_MASTER //캔디케인 마스터 (제련 이벤트)
{
	setting
	{
		AddMenu( MMI_CHRISTMAS_EVENT_08_2014 );
		AddMenu( MMI_CHRISTMAS_EVENT_2020 );
		//AddMenu( MMI_PHMERGE );
	  		  	  
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );

		SetImage
		(
                IDS_CHARACTER_INC_001192
		);
		m_szDialog= "MaFl_Door.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001191
	);
}

mafl_Valentine_Nana // 발렌타인 이벤트 나나
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NANA );
	 
	  	  	  	  
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

		SetImage
		(
                IDS_CHARACTER_INC_001194
		);
		m_szDialog= "MaFl_nana.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001193
	);
}

mafl_Valentine_Jessica // 발렌타인 이벤트 제시카
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_JESSICA );
	 
	  	  	  	  
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

		SetImage
		(
                IDS_CHARACTER_INC_001196
		);
		m_szDialog= "mafl_jessica.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001195
	);
}

mafl_Valentine_Rain // 발렌타인 이벤트 레인
{
	setting
	{
		AddMenu( MMI_DIALOG );
	 
	  	  	  	  
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

		SetImage
		(
                IDS_CHARACTER_INC_001198
		);
		m_szDialog= "MaFl_rain.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001197
	);
}

mafl_Qupid // 발렌타인 큐피트
{
	setting
	{
		//AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE );
		SetIgnorePurchaseTax(); 
		AddVendorItem( 0, IK3_ULTIMATE, -1, 211, 211, 50 );
		//AddMenu( MMI_VALENTAINEVENT );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

		SetImage
		(
                IDS_CHARACTER_INC_001200
		);
		m_szDialog= "MaFl_qupid.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001199
	);
	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001190
	);

	AddVendorSlot( 1,
	IDS_CHARACTER_INC_000785
	);

	AddVendorSlot( 2,
	IDS_CHARACTER_INC_000786
	);

	AddVendorSlot( 3,
	IDS_CHARACTER_INC_000787
	);
}

mafl_MoodyQupid // 변덕스러운 큐피트
{
	setting
	{
		//AddMenu( MMI_DIALOG );
		AddMenu( MMI_WHITEDAY_EXCHANGE01 );
	  	  	  	  
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

		SetImage
		(
                IDS_CHARACTER_INC_001202
		);
		m_szDialog= "mafl_moodyqupid.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001201
	);
}

mafl_madrigalhandael //마드리갈 투어 핸델
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_MADRIGAL_TOUR_EXCHANGE );
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
		SetImage
		(
                IDS_CHARACTER_INC_001180
		);
		m_szDialog= "mafl_madrigalhandael.txt";
	}

	SetName
	(
        IDS_CHARACTER_INC_001207
	);
}



mafl_madrigalellain
{
	setting
	{
		AddMenu( MMI_DIALOG );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );	
				
		SetImage
		(
			IDS_CHARACTER_INC_001076
		);
		m_szDialog= "mafl_madrigalellain.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001209
	);
	
}

maew_enterredrobeman   // 의문의 로브 사내(엘리운 마을)
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001210
		);
		m_szDialog= "maew_enterredrobeman.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001211
	);
}
maew_ainher	// 아인헤르(엘리운 마을)
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//AddMenu( MMI_CARD_UPGRADE );
		AddMenu( MMI_COLLECT03 );
		//SetOutput( false );		
				
		SetImage
		(
			IDS_CHARACTER_INC_001212
		);
		m_szDialog= "maew_ainher.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001213
	);
	
}


mafl_rine
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_12TH_ANNIVERSARY_EXCHANGE01 );
		AddMenu( MMI_12TH_ANNIVERSARY_EXCHANGE02 );
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
		
		SetImage
		(
		IDS_CHARACTER_INC_001218
		);
		m_szDialog= "mafl_rine.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001219
	);
}


MaFl_Helper_premium //프리미엄 버프팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_NPC_BUFF );
		
	
//		( SKILL ID, 스킬레벨, 가능한 플레이어 최소, 최대 레벨, 지속시간(ms) )
		SetBuffSkill( SI_ASS_HEAL_PATIENCE,	20, 1, 190, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_QUICKSTEP,	20, 1, 190, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HASTE, 	20, 1, 190, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CATSREFLEX,	20, 1, 190, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_CANNONBALL,	20, 1, 190, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_MENTALSIGN,	20, 1, 190, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_HEAPUP, 	20, 1, 190, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_BEEFUP,	20, 1, 190, 3600000 );
		SetBuffSkill( SI_ASS_CHEER_ACCURACY,	20, 1, 190, 3600000 );
		SetImage
		(
			IDS_CHARACTER_INC_000703
		);
		m_szDialog= "MaFl_Buffpremium.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001221
	);
}


MaFl_Helper_rental // 렌탈 팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
		SetImage
		(
			IDS_CHARACTER_INC_001178
		);
		m_szDialog= "mafl_rental.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001222
	);
}

MaFl_Helper_rental_premium // 프리미엄 렌탈 팡
{
	setting
	{
		AddMenu( MMI_DIALOG );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001178
		);
		m_szDialog= "mafl_rentalpremium.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001223
	);
}


Mafl_baurang // 열쇠 판매 상인
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_BOXOPEN, -1, 0, 2, 50 );
		m_nStructure= SRT_KEY;
		SetImage
		(
		IDS_CHARACTER_INC_000904
		);
		m_szDialog= "Mafl_baurang.txt";
	}

	SetName
	(
	IDS_CHARACTER_INC_001224
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001225
	);
}


Mafl_Cashshop // 임시 캐시
{
	setting
	{
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_SMELT_COSTUME_MATERIAL, -1, 50, 51, 50 );
		AddVendorItem( 0, IK3_COSTUME_GEN_MAT_CANCEL, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_BARUNA_ELE_PROPTECTION_KEEP, -1, 49, 50, 50 );
		AddVendorItem( 0, IK3_BARUNA_RANDOMOPTION_INIT, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_BARUNA_ELE_PROP_INCREASE, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_ELEORB, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_BARUNA_ENCHANT_RATE, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_GENERAL_RANDOMOPTION_GEN, -1, 190, 190, 50 );
		AddVendorItem( 0, IK3_GENERAL_RANDOMOPTION_SAFE, -1, 1, 1, 50 );
		AddVendorItem( 0, IK3_GENERAL_RANDOMOPTION_INIT, -1, 1, 1, 50 );
		AddVendorItem( 0, IK3_TELEPORTMAP_USER, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_STICK, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_EVENTSUB, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_CLOAK, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_MASK, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_GEM, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_BARUNA_PROTECTION, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_OPERCID, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_BARUNA_PROTECTION_KEEP, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_SMELT_ULTIMATE_MATERIAL, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_SMELT_ACCESSORY_MATERIAL, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_BARUNA_GEN_PIC_MAT_CANCEL, -1, 50, 50, 50 );
		SetOutput( false );

		m_nStructure= SRT_CASH;
		SetImage
		(
		IDS_CHARACTER_INC_000904
		);
		m_szDialog= "";
	}

	SetName
	(
	IDS_CHARACTER_INC_001226
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001227
	);
}

Mafl_Cashshop_two // 임시 캐시
{
	setting
	{
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_POCKET, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_SCROLL, -1, 49, 50, 50 );
		AddVendorItem( 0, IK3_TICKET, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_PARTYSPEEDLEVELUP, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_EXP_RATE, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_PET, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_COOKING, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_VIS, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_DRINK, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_REFRESHER, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_MAPOPEN_DUNGEON, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_SAVEPOTION, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_ELLDINKEY, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_RANDOMOPTION_RETRY, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_SMELT_GENERAL_MATERIAL, -1, 50, 50, 50 );
		AddVendorItem( 0, IK3_COSTUME_RANDOMOPTION_GEN, -1, 50, 50, 50 );
		SetOutput( false );

		m_nStructure= SRT_CASH;
		SetImage
		(
		IDS_CHARACTER_INC_000904
		);
		m_szDialog= "";
	}

	SetName
	(
	IDS_CHARACTER_INC_001226
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001227
	);
}

Mafl_Demianz // 편의상점
{
	setting
	{
		AddMenu( MMI_DIALOG );
		AddMenu( MMI_TRADE  );
		AddVendorItem( 0, IK3_COOKING, -1, 30, 30 50 );
		AddVendorItem( 0, IK3_PILL, -1, 30, 30 50 );
		SetOutput( true );

		m_nStructure= SRT_FOOD;
		SetImage
		(
		IDS_CHARACTER_INC_000858
		);
		m_szDialog= "";
	}

	SetName
	(
	IDS_CHARACTER_INC_001228
	);

	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001229
	);
}

MaFl_Guildcoin // 길드 코인 교환원
{
	setting
	{
		AddMenu( MMI_GUILD_COIN );
		SetImage
		(
			IDS_CHARACTER_INC_000235
		);
		SetOutput( true );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001230
	);
}

MaFl_Cardchanger // 소켓 카드 교환원
{
	setting
	{
		AddMenu( MMI_CARD_EXCHANGE );
		AddMenu( MMI_BARUNA_CARD_EXCHANGE );
		SetImage
		(
			IDS_CHARACTER_INC_000235
		);
		SetOutput( true );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001231
	);
}

MaFl_FLYcoin // 프리프 코인
{
	setting
	{
		//AddMenu( MMI_FLYCOIN_CASH_COSTUME );	// 프리프 코인
		AddMenu( MMI_FLYCOIN_CASH_PET );
		AddMenu( MMI_FLYCOIN_CASH_CONVENIENCE );
		AddMenu( MMI_FLYCOIN_CASH_PARTY );
		AddMenu( MMI_FLYCOIN_CASH_BUFF );
		AddMenu( MMI_FLYCOIN_CASH_FECOSTUME );
		AddMenu( MMI_FLYCOIN_CASH_UPGRADE );
		AddMenu( MMI_FLYCOIN_CASH_PRIMIUM );
		AddMenu( MMI_FLYCOIN_CASH_BARUNA );
		SetImage
		(
			IDS_CHARACTER_INC_000235
		);
		SetOutput( false );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001233
	);
}

MaFl_DragonQueen // 필리핀 요청 용 여왕
{
	setting
	{
		//AddMenu( MMI_DRAGONQUEEN_M );
		//AddMenu( MMI_DRAGONQUEEN_F );
		AddMenu( MMI_HALLOWEENQUEEN );
		SetImage
		(
			IDS_CHARACTER_INC_001234
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001235
	);
}

MaFl_Attandance_1 // 필리핀 요청 출첵 NPC
{
	setting
	{
		AddMenu( MMI_OCTORBERPH_1 );
		SetImage
		(
			IDS_CHARACTER_INC_001236
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001237
	);
}

MaFl_Attandance_2 // 필리핀 요청 출첵 NPC
{
	setting
	{
		AddMenu( MMI_OCTORBERPH_2 );
		SetImage
		(
			IDS_CHARACTER_INC_001236
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001237
	);
}

MaFl_RedRobemanhalloween // 필리핀 요청 할로윈 NPC
{
	setting
	{
		AddMenu( MMI_HALLOWEENQUEEN_PH );
		SetImage
		(
			IDS_CHARACTER_INC_001238
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001239
	);
}

MaFl_SantaPH01 //필리핀 전용 산타
{
	setting
	{
		AddMenu( MMI_CHIRSTMASPH_1 );
		AddMenu( MMI_CHIRSTMASPH_2 );
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
		//SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001240
		);
		m_szDialog= "MaFl_Santa01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001241
	);
}

MaFl_SantaPH02 //필리핀 전용 산타
{
	setting
	{
		AddMenu( MMI_CHIRSTMASPH_3 );
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
		//SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001240
		);
		m_szDialog= "MaFl_Santa01.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001241
	);
}

MaFl_Newyear // 필리핀 2020 신년 이벤트
{
	setting
	{
		AddMenu( MMI_NEWYEAR2020 );
		SetImage
		(
			IDS_CHARACTER_INC_001242
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001243
	);
}

MaFl_TWOMG // 대만 신규 서버 NPC
{
	setting
	{
		AddMenu( MMI_TWNEWSERVER1 );
		AddMenu( MMI_TWNEWSERVER2 );
		SetImage
		(
			IDS_CHARACTER_INC_001244
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001245
	);
}

MaFl_ValentinePH // 필리핀 2020 발렌타인 이벤트
{
	setting
	{
		AddMenu( MMI_VALENTINE2020 );
		SetImage
		(
			IDS_CHARACTER_INC_001200
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001246
	);
}

MaFl_Whitedaymonster // 2020 화이트데이
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_001244
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "MaFl_Whitedaymonster.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001247
	);
}

MaFl_Leprechaun_PH //세인트 패트릭 필리핀
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );

		AddMenu( MMI_SAINT2020 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000858
		);
		m_szDialog= "MaFl_Leprechaun.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001248
	);
}

MaFl_Wood_PH //2020 여름 이벤트 필리핀
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_SUMMER2020 );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001249
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001250
	);
}

MaFl_Darklord //다크로드
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_DEVILWEAPON );
		//AddMenu( MMI_DEVILARMOR );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001251
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001252
	);
}

MaFl_Darkassist 
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_DEVILWEAPON_QUE );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001253
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001254
	);
}


MaFl_Gardener // 필리핀 식목일 이벤트 
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_GROWGREEN );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001255
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001256
	);
}

MaFl_Wedding // 2020 웨딩 이벤트
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_WEDDING );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001257
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001258
	);
}

MaFl_SummerEVE // 2020 섬머 이벤트
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_SUMMER );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001259
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001260
	);
}

MaFl_TreasuerEVE // 필리핀 해적 이벤트
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_TREASUREPH );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001261
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001262
	);
}

MaFl_KORVIP // 한국 VIP NPC
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_DRAGONWINGVIP );
		AddMenu( MMI_VIPHORNOR );
		AddMenu( MMI_VIIPSUNGLASS );
		AddMenu( MMI_DEVILWPTIKET );
		AddMenu( MMI_METEONIKERSET );
		AddMenu( MMI_METEONIKERCLOAK );
		AddMenu( MMI_METEONIKERMASK );
		AddMenu( MMI_RTIERBX );
		AddMenu( MMI_DRAGONWING );
		AddMenu( MMI_COSTUMEBX );
		AddMenu( MMI_ALTAIRBX );
		AddMenu( MMI_ARTIFACTBX );
		AddMenu( MMI_DEVILCLOAK );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001263
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001264
	);
}

MaFl_USAGI
{
	setting
	{
	//	AddMenu( MMI_DIALOG );
		
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_NINJAEVE );
				
		SetImage
		(
			IDS_CHARACTER_INC_001265
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001266
	);
	
}

MaFl_Guildcoin_New // 길드 코인 신규 교환원
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001267
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_GUILDWIN_COIN );
		AddMenu( MMI_GUILD_COIN_NEW );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001268
	);
}

MaFl_Bora_Event // 보라 검투사 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001269
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_BORAEGG_EVENT );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001270
	);
}

MaFl_Fairy_Event // 요정 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001271
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_FAIRY_EVENT );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001272
	);
}

MaFl_BoraJP_Open // 일본 오픈 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001273
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_BORAJAPAN_EVENT );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001274
	);
}

MaFl_BoraJP_Ticket // 일본 오픈 티켓 교환
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001275
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_BORA_ACCESSORY );
		AddMenu( MMI_BORA_DRAGON );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001276
	);
}

MaFl_TWevemt // 대만 오픈 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001275
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_TAIWANOPEN );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001277
	);
}

MaFl_Arwene // 엘프 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001278
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_ELF_EVENT );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001279
	);
}

MaFl_Devilmerchant //데빌머챈트
{
	setting
	{
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		AddMenu( MMI_DEVILWEAPON );
		//AddMenu( MMI_DEVILARMOR );
		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001280
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001281
	);
}

MaFl_Kuzi // 사랑의 바람 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001282
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_LITA_EVENT );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001283
	);
}

MaFl_monncake // 대만 월병 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001284
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_MOONCAKE_EVENT );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001285
	);
}

MaFl_1stanniversary // 북미유럽 1주년이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001286
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_1STANNIVERSARY );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001287
	);
}

MaFl_anniversary // 북미유럽 1주년이벤트
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_001288
		);

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "mafl_anniversary.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001289
	);
}

MaFl_PINACOCO // 2021 할로윈 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001290
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_HALLOWEENPH );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001291
	);
}

MaFl_TWNOV01 // 대만 11월 이벤트 NPC
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001292
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_DUNGEONTICKETONE );
		AddMenu( MMI_DUNGEONTICKETTWO );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001293
	);
}

MaFl_TWNOV02
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001294
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_LEAFEXCHANGETW );


		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001295
	);
}

MaFl_TWNOV03
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetImage
		(
			IDS_CHARACTER_INC_001296
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		m_szDialog= "mafl_twnovevent.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001297
	);
}

MaFl_TWNOV04
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001298
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_LOTTOTICKET );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001299
	);
}

MaFl_Farmer
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001300
		);
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );
		AddMenu( MMI_FARMER );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001301
	);
}

MaFl_FARTHERBEN // 필리핀 크리스마스 이벤트
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001302
		);
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
		//SetLang( LANG_PHP );
		AddMenu( MMI_GABITOKEN );
		AddMenu( MMI_DEATHCLOAK );

		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001303
	);
}

MaFl_CANDYCANE 
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001304
		);

		AddMenu( MMI_CHRISTMAS_EVENT_08_2014 );
		//AddMenu( MMI_CHRISTMAS_EVENT_2020 );
		//AddMenu( MMI_PHMERGE );
	  		  	  
		SetOutput( false );
		//SetLang( LANG_KOR );
		//SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		//SetLang( LANG_GER );
		//SetLang( LANG_FRE );
		//SetLang( LANG_PHP );


		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001305
	);
}

MaFl_floatingmanager 
{
	setting
	{
		SetImage
		(
			IDS_CHARACTER_INC_001306
		);

		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SRCARDCHANGE );
		AddMenu( MMI_18CARDCHANGE );
	  		  	  
		SetOutput( true );
		SetLang( LANG_KOR );
		SetLang( LANG_USA );
		//SetLang( LANG_JAP );
		//SetLang( LANG_THA );
		//SetLang( LANG_TWN );
		SetLang( LANG_GER );
		SetLang( LANG_FRE );
		//SetLang( LANG_PHP );


		m_szDialog= "mafl_floatingmanager.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001307
	);
}

MaFl_KORVIP_2 // 한국 VIP NPC
{
	setting
	{

		AddMenu( MMI_NEWVVIP );
		AddMenu( MMI_VVIPTICKET );
		AddMenu( MMI_VIPRETURN );
		AddMenu( MMI_VIPRETURN_2 );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001308
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001309
	);
}

MaFl_KORVIP_3 // 한국 VIP NPC
{
	setting
	{
		AddMenu( MMI_NEWVIP );
		AddMenu( MMI_VIPVVIP );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001310
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001311
	);
}

MaFl_Floatingwork // 부유성 조사원
{
	setting
	{
		AddMenu( MMI_FLOATINGSEARCH );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001312
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001313
	);
}

MaFl_welcomeback // 복귀 지원 이벤트
{
	setting
	{
		AddMenu( MMI_DIALOG );		
		AddMenu( MMI_22THWELCOMEBACK_TOKEN );
		AddMenu( MMI_22THWELCOMEBACK_TICKET );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001314
		);
		m_szDialog= "mafl_welcomeback.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001315
	);
}

MaFl_NEWBIE2 // 신규 지원 이벤트
{
	setting
	{
		AddMenu( MMI_DIALOG );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001316
		);
		m_szDialog= "mafl_newbies.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001317
	);
}

MaFl_MOTHERSDAY // 어버이날 NPC
{
	setting
	{
		AddMenu( MMI_CARNATION );
		AddMenu( MMI_CARNATION_ACCESSORY );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_000924
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_000925
	);
}

MaFl_Accesoremerchant // 필리핀 악세서리 교환 NPC
{
	setting
	{
		AddMenu( MMI_MAYACCESORY_PH );
		AddMenu( MMI_TRADE );
		SetIgnorePurchaseTax(); 
		AddVendorItem( 0, IK3_ULTIMATE, -1, 217, 217, 50 );


		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001318
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001319
	);
	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001190
	);

}


MaFl_Dakaneweapon // 큐리온 무기 교환
{
	setting
	{
		AddMenu( MMI_ELITEWEAPON_PH );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001320
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001321
	);
}

MaFl_Dakaneaccesory // 엘리트 악세 교환
{
	setting
	{

		AddMenu( MMI_ELITEACCESORY_PH );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001322
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001323
	);
}

MaFl_Sakura // 무사 이벤트
{
	setting
	{

		AddMenu( MMI_DIALOG );
		AddMenu( MMI_SAKURALETTER );
		AddMenu( MMI_SAKURAPETAL );
		AddMenu( MMI_SAKURACLOTH );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001324
		);
		m_szDialog= "mafl_sakura.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001325
	);
}

MaFl_1AnniversaryTW // 대만 1주년 이벤트
{
	setting
	{

		AddMenu( MMI_DIALOG );
		AddMenu( MMI_ANNIVERSARY01 );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001326
		);
		m_szDialog= "mafl_anniversarytw.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001327
	);
}

MaFl_AzuriteExchange // 필리핀 귀족 세트 교환
{
	setting
	{

		AddMenu( MMI_22THUPDATE01 );
		AddMenu( MMI_22THUPDATE02 );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001328
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001329
	);
}

MaFl_PcoinExchange
{
	setting
	{

		AddMenu( MMI_PMCOIN );
		AddMenu( MMI_TRADE );
		SetIgnorePurchaseTax(); 
		AddVendorItem( 0, IK3_ULTIMATE, -1, 219, 219, 50 );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001330
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001331
	);
	AddVendorSlot( 0,
	IDS_CHARACTER_INC_001190
	);
}

MaFl_PcoinExchange_2
{
	setting
	{

		AddMenu( MMI_PMCOIN_CONSUMABLE );
		AddMenu( MMI_PMCOIN_FASHION );
		AddMenu( MMI_PMCOIN_FURNITURE );
		AddMenu( MMI_PMCOIN_GOTCHA );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001332
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001333
	);
}

MaFl_Pcoinquest
{
	setting
	{

		AddMenu( MMI_DIALOG );
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001334
		);
		m_szDialog= "mafl_pcoinquest.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001335
	);
}

MaFl_PcoinExchange_3
{
	setting
	{

		AddMenu( MMI_PMCOIN_CONSUMABLE );
		AddMenu( MMI_PMCOIN_FASHION );
		AddMenu( MMI_PMCOIN_FURNITURE );
		//AddMenu( MMI_PMCOIN_GOTCHA );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );


		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001336
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001337
	);
}

MaFl_SUMMER_2022
{
	setting
	{

		AddMenu( MMI_SUMMEREU_1 );
		AddMenu( MMI_SUMMEREU_2 );
		AddMenu( MMI_SUMMEREU_3 );
		AddMenu( MMI_SUMMEREU_4 );

		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001338
		);
		m_szDialog= "";
	}

	SetName
	(
		IDS_CHARACTER_INC_001339
	);
}

MaFl_HUNTINGPENG
{
	setting
	{
		AddMenu( MMI_DIALOG );
		SetOutput( false );
	//	SetLang( LANG_KOR );
	//	SetLang( LANG_USA );
	//	SetLang( LANG_JAP );
	//	SetLang( LANG_THA );
	//	SetLang( LANG_TWN );
	//	SetLang( LANG_GER );
	//	SetLang( LANG_FRE );
	//	SetLang( LANG_PHP );

		//SetMusic();
		SetImage
		(
			IDS_CHARACTER_INC_001340
		);
		m_szDialog= "mafl_huntingtw.txt";
	}

	SetName
	(
		IDS_CHARACTER_INC_001341
	);
}