DST_STR = 1
DST_DEX = 2
DST_INT = 3
DST_STA = 4 

-- II_WEA_SWO_LONG (No. 23) equip function
function F23_equip( pMover )
	Trace( "LONG Sword equipped" )
	
	SetDestParam( pMover, DST_STR, 3 );
	return 1
end

-- II_WEA_SWO_LONG (No. 23) unequip function
function F23_unequip( pMover )
	Trace( "LONG Sword unequipped" )
	ResetDestParam( pMover, DST_STR, 3 );
	return 1
end

 
