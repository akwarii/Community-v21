#pragma once

class FLWUser;
class FLItemElem;

//ret : used/applied count

class IItem_UseFunc
{
public:
	virtual bool			Use( FLWSUser & kUser, FLItemElem & io_kUseItem, CAr & ar )= 0;		
};

class IItem_ApplyFunc
{
public:
	virtual bool			Apply( FLWSUser & kUser, FLItemElem & io_kUseItem, FLItemElem & io_kDestItem, CAr & ar )	= 0;
};

//Period expired
//Delete // Type that is deleted on use : other type\t//\tbPermanence
//Item that must be equipped to be used

