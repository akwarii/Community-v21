// Quiz.h: interface for the CQuiz class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_QUIZ_H__96B9AD5D_E263_4FAB_AA19_715640D07381__INCLUDED_)
#define AFX_QUIZ_H__96B9AD5D_E263_4FAB_AA19_715640D07381__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#if defined(__DBSERVER) || defined(__WORLDSERVER)
#include <network/FLAr.h>
#define		REMAIN_QUIZ			30
#endif // defined(__DBSERVER) || defined(__WORLDSERVER)
#define		TYPE_OX				1
#define		TYPE_4C				2
#define		MAX_EXAMPLE			4
#define		MAX_QUIZ_SIZE		1024
#define		LIMIT_USER_COUNT	50


class CQuiz 
{
public:
	enum {	QE_CLOSE, QE_OPEN, QE_CLOSE_WAIT, QE_WATCHINGZONE_OPEN, QE_QUESTION, QE_CORRECT_ANSWER, QE_DROP_OUT, QE_WINNER	};
	
	CQuiz();
	~CQuiz();
	
	static CQuiz* GetInstance();

	void	SetType( int nType )	{	m_nType = nType;	}
	int		GetType()	{	return m_nType;	}

private:
	int			m_nType;		// O/X or multiple choice...
	
#if defined(__DBSERVER) || defined(__WORLDSERVER)
public:
	typedef struct _QUIZLIST
	{
		int		nQuizId;		// Quiz id
		CString	strQuestion;	// Quiz question
		int		nCorrect;		// Quiz answer
		int		nItemId;		// Item id to give when the answer is correct
		int		nItemNum;		// Item count
		
		void Serialize( CAr & ar )
		{
			if( ar.IsStoring() )
			{
				ar << nQuizId;
				ar.WriteString( strQuestion );
				ar << nCorrect;
				ar << nItemId;
				ar << nItemNum;
			}
			else
			{
				ar >> nQuizId;
				char szTemp[MAX_QUIZ_SIZE] = {0, };
				ar.ReadString( szTemp, _countof( szTemp ) );
				strQuestion = szTemp;
				strQuestion.Replace( "|", "\r\n" );
				ar >> nCorrect;
				ar >> nItemId;
				ar >> nItemNum;
			}
		}
	} QUIZLIST;
	typedef std::vector<QUIZLIST>	VEC_QUIZLIST;
	
	void	SetAutoMode( BOOL bAuto )	{	m_bAuto = bAuto;	}
	BOOL	IsAutoMode()	{	return m_bAuto;		}
	void	SetRun( BOOL bRun )		{	m_bRun = bRun;	}
	BOOL	IsRun()		{	return m_bRun;	}
	DWORD	GetEntranceTime()	{	return m_dwEntranceTime;	}
	void	Clear();
	void	LoadScript();
#endif // defined(__DBSERVER) || defined(__WORLDSERVER)
	
#if defined(__CLIENT) || defined(__WORLDSERVER)
public:
	enum {	ZONE_QUIZ = 100, ZONE_1, ZONE_2, ZONE_3, ZONE_4, ZONE_WATCHING, ZONE_EXIT	};
	
	void	SetState( int nState )	{	m_nState = nState;	}
	int		GetState()	{	return m_nState;	}
	void	InitQuizData( int nType );
	int		GetZoneType( CMover* pMover );
#endif // defined(__CLIENT) || defined(__WORLDSERVER)
	
#ifdef __WORLDSERVER
public:
	void	SetNextTime( DWORD dwNextTime )		{	m_dwNextTime = dwNextTime;	}
	DWORD	GetNextTime()		{	return m_dwNextTime;	}
	
	void	Process();
	void	OpenQuizEvent();
	void	MakeQuizList( QUIZLIST & QL );
	void	SetNPC();
	void	RemoveNPC();
	void	NoticeMessage();
	int		EntranceQuizEvent( FLWSUser* pUser );
	int		TeleportToQuizEvent( FLWSUser* pUser, int nZone );
	D3DXVECTOR3	GetTeleportPos( int nZone );
	void	DropOutWrongUser( int nQuizId, int nCorrect, int nItemId = 0, int nItemNum = 0 );
	BOOL	PtInCorrectZoneRect( FLWSUser* pUser, int nCorrect );
	int		GetUserSelectExample( FLWSUser* pUser );
	void	GoOut( FLWSUser* pUser );
	void	CloseQuizEvent();
private:
	BOOL	IsInQuizEventPlayer( CWorld* pWorld, int nLayer, int nIndex );
#endif // __WORLDSERVER
	
#if defined(__DBSERVER) || defined(__WORLDSERVER)
private:
	BOOL			m_bAuto;						// GM or Auto
	BOOL			m_bRun;
	DWORD			m_dwEntranceTime;				// Entry time
	
public:
	int				m_nQuizSize;					// Number of quiz questions
	VEC_QUIZLIST	m_vecQuizList;					// Quiz list
#endif // defined(__DBSERVER) || defined(__WORLDSERVER)
	
#if defined(__CLIENT) || defined(__WORLDSERVER)
private:
	int				m_nState;						// Progress state
	
	typedef struct _QUIZDATA
	{
		D3DXVECTOR3		vQuizZonePos;				// Quiz zone coordinates
		D3DXVECTOR3		vWatchingZonePos;			// Waiting zone coordinates
		D3DXVECTOR3		aExamplePos[MAX_EXAMPLE];	// Question view coordinates
		CRect			aExampleRect[MAX_EXAMPLE];	// Question view area
		CRect			QuizEventRect;				// Quiz event zone area
	} QUIZDATA;
	
public:
	QUIZDATA		m_sQuizData;
	//	CObj*			m_pVObj;
	//	CObj*			m_pHObj;
#endif // defined(__CLIENT) || defined(__WORLDSERVER)
	
#ifdef __WORLDSERVER
private:
	struct QUIZNPC
	{
		OBJID	idNpc;
		DWORD	dwNPCId;
		string	strCharKey;
		D3DXVECTOR3	vPos;
	};

	BOOL			m_bSelectLog;
	int				m_nChannel;						// Active channel
	int				m_nQuizCount;					// Number of questions solved
	DWORD			m_dwWaitTime;					// Waiting time
	DWORD			m_dwQuestionTime;				// Question solving time
	DWORD			m_dwAnswerTime;					// Answer reveal time
	DWORD			m_dwWatchingZoneOpenTime;		// Waiting zone open time
	DWORD			m_dwCloseWaitTime;				// Quiz event end waiting time
	DWORD			m_dwNextTime;
	DWORD			m_dwPrizeItemId;				// Prize item ID to give
	int				m_nPrizeItemNum;				// Prize item count to give

	QUIZNPC			m_sNPC;
#endif // __WORLDSERVER
	
#ifdef __CLIENT
public:
	std::string			m_strQuestion;
	int				m_nQCount;
#endif // __CLIENT
};

#endif // !defined(AFX_QUIZ_H__96B9AD5D_E263_4FAB_AA19_715640D07381__INCLUDED_)
