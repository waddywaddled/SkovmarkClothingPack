//! Skovmark: "spawn on radio operators" (Game Master option, Conflict) only looks for a radio worn as a backpack.
//! A man-pack radio that is part of the worn webbing now counts too.
modded class SCR_PlayerRadioSpawnPoint
{
	//------------------------------------------------------------------------------------------------
	//! Long-range radio that sits in one of the slots of a vest
	protected bool SKV_IsVestRadio(IEntity item)
	{
		if (!item)
			return false;

		SCR_RadioComponent radio = SCR_RadioComponent.Cast(item.FindComponent(SCR_RadioComponent));
		if (!radio || radio.GetType() != EGadgetType.RADIO_BACKPACK)
			return false;

		BaseLoadoutClothComponent cloth = BaseLoadoutClothComponent.Cast(item.FindComponent(BaseLoadoutClothComponent));
		return !cloth || !cloth.GetAreaType() || !cloth.GetAreaType().IsInherited(LoadoutBackpackArea);
	}

	//------------------------------------------------------------------------------------------------
	//! The long-range radio in the vest the player wears now
	protected IEntity SKV_GetWornVestRadio()
	{
		if (!m_TargetPlayer)
			return null;

		EquipedLoadoutStorageComponent worn = EquipedLoadoutStorageComponent.Cast(m_TargetPlayer.FindComponent(EquipedLoadoutStorageComponent));
		if (!worn)
			return null;

		IEntity vest = worn.GetClothFromArea(LoadoutVestArea);
		if (!vest)
			return null;

		ClothNodeStorageComponent slots = ClothNodeStorageComponent.Cast(vest.FindComponent(ClothNodeStorageComponent));
		if (!slots)
			return null;

		for (int i = 0, count = slots.GetSlotsCount(); i < count; i++)
		{
			IEntity part = slots.Get(i);
			if (SKV_IsVestRadio(part))
				return part;
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	override protected void OnItemAdded(IEntity item, BaseInventoryStorageComponent storageOwner)
	{
		super.OnItemAdded(item, storageOwner);

		if (m_bIsActive || !SKV_IsVestRadio(item) || SKV_GetWornVestRadio() != item)
			return;

		// same steps as SCR_PlayerSpawnPoint.ActivateSpawnPoint
		SetFaction(m_CachedFaction);
		ClearFlags(EntityFlags.STATIC, false);
		GetGame().GetCallqueue().CallLater(UpdateSpawnPos, m_fUpdateInterval * 1000, true);
		m_bIsActive = true;
		Replication.BumpMe();
	}

	//------------------------------------------------------------------------------------------------
	override protected void OnItemRemoved(IEntity item, BaseInventoryStorageComponent storageOwner)
	{
		super.OnItemRemoved(item, storageOwner);

		if (!m_bIsActive || !SKV_IsVestRadio(item))
			return;

		// same steps as SCR_PlayerSpawnPoint.DeactivateSpawnPoint
		SetFaction(null);
		SetFlags(EntityFlags.STATIC, false);
		GetGame().GetCallqueue().Remove(UpdateSpawnPos);
		m_bIsActive = false;
		Replication.BumpMe();
	}

	//------------------------------------------------------------------------------------------------
	override protected void ActivateSpawnPoint()
	{
		super.ActivateSpawnPoint();

		IEntity radio = SKV_GetWornVestRadio();
		if (radio)
			OnItemAdded(radio, null);
	}
}
