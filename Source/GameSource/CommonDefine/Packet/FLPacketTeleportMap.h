
#ifndef	__FLPACKETTELEPORTMAP_H__
#define	__FLPACKETTELEPORTMAP_H__


#include "FLPacket.h"
#include "../FLTypes.h"
#include "../Spec/FLSpecStruct.h"


//////////////////////////////////////////////////////////////////////////
// Teleport map related
enum
{
	MAX_TELEPORT_MAP_USER_POINT			= 5,	// Maximum number of user-registered points
	MAX_TELEPORT_MAP_USER_POINT_NAME	= 17,	// Including null
};


// Teleport request
class	FLPacketTeleportMapToPointReq : public FLPacket
{
public:

	FLPacketTeleportMapToPointReq();

	DWORD	dwItemObjID;	// Teleport map item

	BYTE	byType;			// Teleport ID type
	DWORD	dwTeleportID;	// Teleport ID

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// Request to register the current location on a teleport map item
class	FLPacketTeleportMapAddMyPointReq : public FLPacket
{
public:

	FLPacketTeleportMapAddMyPointReq();

	DWORD	dwItemObjID;	// Teleport map item

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// Request to edit the registered location name of a teleport map item
class	FLPacketTeleportMapChgPointNameReq : public FLPacket
{
public:

	FLPacketTeleportMapChgPointNameReq();

	DWORD		dwItemObjID;									// Teleport map item

	DWORD		dwUserPointID;									// User-registered point index
	TCHAR		szPointName[MAX_TELEPORT_MAP_USER_POINT_NAME];	// User-registered point name

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// Request to delete a registered location of a teleport map item
class	FLPacketTeleportMapDelPointReq : public FLPacket
{
public:

	FLPacketTeleportMapDelPointReq();

	DWORD	dwItemObjID;	// Teleport map item
	DWORD	dwUserPointID;	// User-registered point index

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// Request to delete all registered locations of a teleport map item
class	FLPacketTeleportMapDelAllPointReq : public FLPacket
{
public:

	FLPacketTeleportMapDelAllPointReq();

	DWORD	dwItemObjID;	// Teleport map item

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


//////////////////////////////////////////////////////////////////////////
// client
//////////////////////////////////////////////////////////////////////////

// Open teleport map
class	FLSnapshotTeleportMapOpenNoti : public FLPacket
{
public:

	FLSnapshotTeleportMapOpenNoti();

	DWORD								dwItemObjID;	// Item
	BYTE								byType;			// Teleport type

	std::vector< T_TELEPORTMAP_POINT >	vecUserPoints;	// User-registered point data

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Teleport request response
class	FLSnapshotTeleportMapToPointAck : public FLPacket
{
public:

	FLSnapshotTeleportMapToPointAck();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Response to registering the current location on a teleport map item
class	FLSnapshotTeleportMapAddMyPointAck : public FLPacket
{
public:

	FLSnapshotTeleportMapAddMyPointAck();

	T_TELEPORTMAP_POINT	tUserPoint;	// Registered point

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Response to editing the registered location name of a teleport map item
class	FLSnapshotTeleportMapChgPointNameAck : public FLPacket
{
public:

	FLSnapshotTeleportMapChgPointNameAck();

	T_TELEPORTMAP_POINT	tUserPoint;	// Changed point

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// Response to deleting a registered location of a teleport map item
class	FLSnapshotTeleportMapDelPointAck : public FLPacket
{
public:

	FLSnapshotTeleportMapDelPointAck();

	T_TELEPORTMAP_POINT	tUserPoint;	// Deleted point

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// Response to deleting all registered locations of a teleport map item
class	FLSnapShotTeleportMapDelAllPointAck : public FLPacket
{
public:

	FLSnapShotTeleportMapDelAllPointAck();

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};



//////////////////////////////////////////////////////////////////////////
// Server-to-server communication
//////////////////////////////////////////////////////////////////////////

// Teleport map user registration list (DatabaseServer->WorldServer)
class	FLPacketTeleportMapPointListNoti : public FLPacket
{
public:

	FLPacketTeleportMapPointListNoti();

	OBJID									dwPlayerID;		// User ID
	// User-registered point data
	std::vector< T_TELEPORTMAP_POINT >	vecUserPoints;

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};

// Teleport map user registration notification (WorldServer->DatabaseServer)
class	FLPacketTeleportMapAddPointNoti : public FLPacket
{
public:

	FLPacketTeleportMapAddPointNoti();

	OBJID				dwPlayerID;	// User ID
	T_TELEPORTMAP_POINT	tUserPoint;	// Deleted point

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// Teleport map user registered location name edit notification (WorldServer->DatabaseServer)
class	FLPacketTeleportMapChgPointNameNoti : public FLPacket
{
public:

	FLPacketTeleportMapChgPointNameNoti();

	OBJID				dwPlayerID;	// User ID
	T_TELEPORTMAP_POINT	tUserPoint;	// Deleted point

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};


// Teleport map user registered location delete notification (WorldServer->DatabaseServer)
class	FLPacketTeleportMapDelPointNoti : public FLPacket
{
public:

	FLPacketTeleportMapDelPointNoti();

	OBJID				dwPlayerID;	// User ID
	T_TELEPORTMAP_POINT	tUserPoint;		// Deleted point

private:

	bool	BodySerialize( CAr& kAr )	const;
	bool	BodyDeserialize( CAr& kAr );

};





#endif
