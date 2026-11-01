#pragma once

#include <minigamebase.h>

class CMiniGameArithmetic :	public CMiniGameBase
{
public:
	CMiniGameArithmetic(void);
	CMiniGameArithmetic( CMiniGameBase* pMiniGame );
	virtual ~CMiniGameArithmetic(void);

	virtual BOOL Excute( FLWSUser* pUser, __MINIGAME_PACKET* pMiniGamePacket );

private:
	void	InitPrimeNumber();
	int		GetDivisor( int nDivided );	// Find operands whose division result is an integer.
	string	MakeQuestion();
	int		Calculate( int n1, int& n2, int nOper );
	char	GetOperatorCh( int nOper );

	int m_nResult;
	int m_nCorrectCount;
	std::vector<int>	m_vecnPrimeNumber;		// List of primes used to combine operands when the operator is division
};

