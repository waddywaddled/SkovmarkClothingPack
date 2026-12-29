//! Pouch that only takes, or never takes, items for one kind of magazine well.
//! Used by the Rifle Grenadier webbing: the rifle grenades have a pouch of their own.
//! Also used by the mortar pack: it carries far more than a field pack, so it takes nothing but mortar ammunition.
class SKV_PouchStorageComponentClass : SCR_UniversalInventoryStorageComponentClass
{
}

class SKV_PouchStorageComponent : SCR_UniversalInventoryStorageComponent
{
	[Attribute("", UIWidgets.EditBox, "Only takes items for this magazine well (class name). Empty: takes anything.")]
	protected string m_sOnlyMagazineWell;

	[Attribute("", UIWidgets.EditBox, "Never takes items for this magazine well (class name).")]
	protected string m_sNotMagazineWell;

	[Attribute("", UIWidgets.EditBox, "Only takes items whose prefab file name contains this text. Empty: takes anything.")]
	protected string m_sOnlyFilesWith;

	protected static ref map<ResourceName, string> s_mPrefabWells = new map<ResourceName, string>();

	//------------------------------------------------------------------------------------------------
	protected bool SKV_IsWellAllowed(string well)
	{
		if (!m_sOnlyMagazineWell.IsEmpty() && well != m_sOnlyMagazineWell)
			return false;

		return m_sNotMagazineWell.IsEmpty() || well != m_sNotMagazineWell;
	}

	//------------------------------------------------------------------------------------------------
	protected bool SKV_IsFileAllowed(ResourceName prefab)
	{
		return m_sOnlyFilesWith.IsEmpty() || FilePath.StripPath(prefab.GetPath()).Contains(m_sOnlyFilesWith);
	}

	//------------------------------------------------------------------------------------------------
	protected bool SKV_IsFileAllowed(IEntity item)
	{
		if (m_sOnlyFilesWith.IsEmpty())
			return true;

		return item && item.GetPrefabData() && SKV_IsFileAllowed(item.GetPrefabData().GetPrefabName());
	}

	//------------------------------------------------------------------------------------------------
	protected static string SKV_GetWell(IEntity item)
	{
		if (!item)
			return string.Empty;

		BaseMagazineComponent magazine = BaseMagazineComponent.Cast(item.FindComponent(BaseMagazineComponent));
		if (!magazine || !magazine.GetMagazineWell())
			return string.Empty;

		return magazine.GetMagazineWell().Type().ToString();
	}

	//------------------------------------------------------------------------------------------------
	protected static string SKV_GetWell(ResourceName prefab)
	{
		string well;
		if (s_mPrefabWells.Find(prefab, well))
			return well;

		Resource resource = Resource.Load(prefab);
		if (resource && resource.IsValid())
		{
			IEntityComponentSource magazine = SCR_BaseContainerTools.FindComponentSource(resource, "MagazineComponent");
			if (magazine)
			{
				BaseContainer wellSource = magazine.GetObject("MagazineWell");
				if (wellSource)
					well = wellSource.GetClassName();
			}
		}

		s_mPrefabWells.Set(prefab, well);
		return well;
	}

	//------------------------------------------------------------------------------------------------
	override bool CanStoreItem(IEntity item, int slotID)
	{
		if (!SKV_IsFileAllowed(item) || !SKV_IsWellAllowed(SKV_GetWell(item)))
			return false;

		return super.CanStoreItem(item, slotID);
	}

	//------------------------------------------------------------------------------------------------
	override bool CanStoreResource(ResourceName resourceName, int slotID)
	{
		if (!SKV_IsFileAllowed(resourceName) || !SKV_IsWellAllowed(SKV_GetWell(resourceName)))
			return false;

		return super.CanStoreResource(resourceName, slotID);
	}

	//------------------------------------------------------------------------------------------------
	override bool CanReplaceItem(IEntity nextItem, int slotID)
	{
		if (!SKV_IsWellAllowed(SKV_GetWell(nextItem)))
			return false;

		return super.CanReplaceItem(nextItem, slotID);
	}
}
