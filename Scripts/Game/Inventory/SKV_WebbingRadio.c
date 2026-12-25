//! Skovmark: the place for the Feltradio M/60 on the radio webbing. Only an item of this kind fits in it.
class SKV_LoadoutRadioArea : LoadoutAreaType
{
}

//! The radio on a webbing
class SKV_WebbingRadio
{
	//------------------------------------------------------------------------------------------------
	//! Is this item a radio made for the radio place of a webbing?
	static bool IsWebbingRadio(IEntity item)
	{
		if (!item)
			return false;

		BaseLoadoutClothComponent cloth = BaseLoadoutClothComponent.Cast(item.FindComponent(BaseLoadoutClothComponent));
		return cloth && SKV_LoadoutRadioArea.Cast(cloth.GetAreaType());
	}

	//------------------------------------------------------------------------------------------------
	//! The place for the radio, null if this webbing has none
	static InventoryStorageSlot GetPlace(BaseInventoryStorageComponent webbing)
	{
		if (!ClothNodeStorageComponent.Cast(webbing))
			return null;

		for (int i = 0, count = webbing.GetSlotsCount(); i < count; i++)
		{
			LoadoutSlotInfo slot = LoadoutSlotInfo.Cast(webbing.GetSlot(i));
			if (slot && SKV_LoadoutRadioArea.Cast(slot.GetAreaType()))
				return slot;
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	//! The radio that is on the webbing now, null if its place is empty
	static IEntity GetRadio(BaseInventoryStorageComponent webbing)
	{
		InventoryStorageSlot place = GetPlace(webbing);
		if (!place)
			return null;

		return place.GetAttachedEntity();
	}

	//------------------------------------------------------------------------------------------------
	//! The game only lists what is in the pouches of a webbing. The radio comes first in the list.
	static void AddToList(notnull array<IEntity> items, BaseInventoryStorageComponent webbing)
	{
		IEntity radio = GetRadio(webbing);
		if (radio && !items.Contains(radio))
			items.InsertAt(radio, 0);
	}
}

//! The game's "Pick up" only looks for room in pouches and backpacks. The radio may also go back to its free place on the webbing.
modded class SCR_PickUpItemAction
{
	//------------------------------------------------------------------------------------------------
	override bool CanBePerformedScript(IEntity user)
	{
		if (super.CanBePerformedScript(user))
			return true;

		if (!user || !m_Item || !SKV_WebbingRadio.IsWebbingRadio(m_Item.GetOwner()))
			return false;

		RplComponent rplComponent = RplComponent.Cast(user.FindComponent(RplComponent));
		if (!rplComponent || !rplComponent.IsOwner())
			return false;

		SCR_InventoryStorageManagerComponent inventoryManager = SCR_InventoryStorageManagerComponent.Cast(user.FindComponent(SCR_InventoryStorageManagerComponent));
		if (!inventoryManager || !inventoryManager.IsAnimationReady() || inventoryManager.IsInventoryLocked() || !inventoryManager.CanInsertItem(m_Item.GetOwner(), EStoragePurpose.PURPOSE_EQUIPMENT_ATTACHMENT))
			return false;

		SetCannotPerformReason("");
		return true;
	}
}

//! The radio in the inventory: a plain item, not a container that can be opened
class SKV_InventorySlotRadioUI : SCR_InventorySlotUI
{
	//------------------------------------------------------------------------------------------------
	override BaseInventoryStorageComponent GetAsStorage()
	{
		return null;
	}

	//------------------------------------------------------------------------------------------------
	//! No bar for the room inside
	override BaseInventoryStorageComponent GetStorageComponent()
	{
		return null;
	}
}

modded class SCR_InventoryStorageBaseUI
{
	//------------------------------------------------------------------------------------------------
	override void GetAllItems(out notnull array<IEntity> pItemsInStorage, BaseInventoryStorageComponent pStorage = null)
	{
		super.GetAllItems(pItemsInStorage, pStorage);
		SKV_WebbingRadio.AddToList(pItemsInStorage, pStorage);
	}

	//------------------------------------------------------------------------------------------------
	override protected SCR_InventorySlotUI CreateSlotUI(InventoryItemComponent pComponent, SCR_ItemAttributeCollection pAttributes = null)
	{
		if (pComponent && SKV_WebbingRadio.IsWebbingRadio(pComponent.GetOwner()))
			return new SKV_InventorySlotRadioUI(pComponent, this, false);

		return super.CreateSlotUI(pComponent, pAttributes);
	}
}

//! The list of things on the ground
modded class SCR_InventoryStorageLootUI
{
	//------------------------------------------------------------------------------------------------
	override protected SCR_InventorySlotUI CreateSlotUI(InventoryItemComponent pComponent, SCR_ItemAttributeCollection pAttributes = null)
	{
		if (pComponent && !GetCurrentNavigationStorage() && SKV_WebbingRadio.IsWebbingRadio(pComponent.GetOwner()))
		{
			SCR_ItemAttributeCollection attributes = SCR_ItemAttributeCollection.Cast(pComponent.GetAttributes());
			if (attributes && attributes.IsVisible(pComponent))
				return new SKV_InventorySlotRadioUI(pComponent, this, true, pAttributes: attributes);
		}

		return super.CreateSlotUI(pComponent, pAttributes);
	}
}

//! The list of the webbing the player wears
modded class SCR_InventoryStorageLBSUI
{
	//------------------------------------------------------------------------------------------------
	override void GetAllItems(out notnull array<IEntity> pItemsInStorage, BaseInventoryStorageComponent pStorage = null)
	{
		super.GetAllItems(pItemsInStorage, pStorage);

		if (pStorage)
			SKV_WebbingRadio.AddToList(pItemsInStorage, pStorage);
		else
			SKV_WebbingRadio.AddToList(pItemsInStorage, m_Storage);
	}
}
