#ifndef __SERIAL_NUMBER_H__
#define	__SERIAL_NUMBER_H__


class	CSerialNumberRequest
{
public:

	virtual ~CSerialNumberRequest()	{}

	virtual void	Request()	= 0;
};

class	CSerialNumber
{
public:

	enum
	{
		SN_TYPE_ITEM			= 1,			// Serial number item type ID
	};

	enum
	{
		SN_END_NUMBER			= 0xFFFFFFFE,	// Last serial number value
		SN_IGNORE_SERIAL_NUMBER	= 0xFFFFFFFF,	// Fixed serial number value that ignores duplicates (used for Shop items)
	};

	static	CSerialNumber*	GetInstance();

// constructions
	virtual ~CSerialNumber();

// operations
	virtual	bool			Init( CSerialNumberRequest * pRequest )			= 0;
	virtual bool			Add( SERIALNUMBER iStart, SERIALNUMBER iEnd )	= 0;
	virtual SERIALNUMBER	Get()		= 0;

	// TODO Temporary function for confirming serial number initialization is complete
	virtual bool			IsInit()	= 0;

	//////////////////////////////////////////////////////////////////////////
	virtual bool			IsManaged()	= 0;
	// Let's lump it here for now
	virtual void			InsertSerialNumber( SERIALNUMBER iSerialNumber )	= 0;
	virtual	void			RemoveSerialNumber( SERIALNUMBER iSerialNumber )	= 0;
	//////////////////////////////////////////////////////////////////////////

};

#endif	// __SERIAL_NUMBER_H__
