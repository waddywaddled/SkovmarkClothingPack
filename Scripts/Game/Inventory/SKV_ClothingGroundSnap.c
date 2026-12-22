//! Skovmark: after the game drops one of our items, rest its lowest point exactly on the surface
//! below it, so weapons, magazines and gear never hover above (or sink into) the ground.
//! Only touches items whose prefab is one of ours (file name starting with SKV_).
class SKV_ClothingGroundSnap
{
	protected static const float MAX_CORRECTION = 0.5;	//!< ignore odd results bigger than this (m)

	//------------------------------------------------------------------------------------------------
	static bool IsSkovmarkItem(IEntity owner)
	{
		EntityPrefabData prefabData = owner.GetPrefabData();
		if (!prefabData)
			return false;

		string name = prefabData.GetPrefabName();
		return name.Contains("/SKV_");
	}

	//------------------------------------------------------------------------------------------------
	//! Moves the item up or down so its lowest point touches the surface. Returns the correction (m).
	static float Snap(IEntity owner)
	{
		if (!owner || owner.GetParent())
			return 0;

		BaseWorld world = owner.GetWorld();
		if (!world)
			return 0;

		vector mat[4];
		owner.GetWorldTransform(mat);

		vector mins, maxs;
		owner.GetWorldBounds(mins, maxs);
		if (maxs[1] <= mins[1])
			return 0;

		vector probe = mat[3];
		probe[1] = mins[1];
		float groundY;
		if (!GroundY(world, probe, owner, groundY))
			return 0;

		float correction = groundY - mins[1];
		if (Math.AbsFloat(correction) < 0.002 || Math.AbsFloat(correction) > MAX_CORRECTION)
			return 0;

		mat[3] = mat[3] + vector.Up * correction;
		owner.SetWorldTransform(mat);
		owner.Update();
		return correction;
	}

	//------------------------------------------------------------------------------------------------
	//! Surface (terrain, buildings, props) under a point. Other dropped items and characters are ignored.
	static bool GroundY(BaseWorld world, vector pos, IEntity owner, out float y)
	{
		TraceParam param = new TraceParam();
		param.Start = pos + vector.Up * 0.5;
		param.End = pos - vector.Up * 1.0;
		param.Flags = TraceFlags.WORLD | TraceFlags.ENTS;
		param.Exclude = owner;
		param.LayerMask = EPhysicsLayerPresets.Projectile;

		float fraction = world.TraceMove(param, GroundFilter);
		if (fraction >= 1)
			return false;

		y = param.Start[1] + (param.End[1] - param.Start[1]) * fraction;
		return true;
	}

	//------------------------------------------------------------------------------------------------
	static bool GroundFilter(notnull IEntity e)
	{
		if (e.FindComponent(InventoryItemComponent))
			return false;

		if (ChimeraCharacter.Cast(e))
			return false;

		return true;
	}
}

//! Weapons and gear (script classes): run the snap when one of our items has been placed on the ground

modded class ScriptedBaseInventoryStorageComponent
{
	//------------------------------------------------------------------------------------------------
	override protected void OnPlacedOnGround()
	{
		super.OnPlacedOnGround();
		IEntity owner = GetOwner();
		if (owner && SKV_ClothingGroundSnap.IsSkovmarkItem(owner))
			SKV_ClothingGroundSnap.Snap(owner);
	}
}

modded class SCR_UniversalInventoryStorageComponent
{
	//------------------------------------------------------------------------------------------------
	override protected void OnPlacedOnGround()
	{
		super.OnPlacedOnGround();
		IEntity owner = GetOwner();
		if (owner && SKV_ClothingGroundSnap.IsSkovmarkItem(owner))
			SKV_ClothingGroundSnap.Snap(owner);
	}
}

modded class SCR_HeadgearInventoryItemComponent
{
	//------------------------------------------------------------------------------------------------
	override protected void OnPlacedOnGround()
	{
		super.OnPlacedOnGround();
		IEntity owner = GetOwner();
		if (owner && SKV_ClothingGroundSnap.IsSkovmarkItem(owner))
			SKV_ClothingGroundSnap.Snap(owner);
	}
}

//! Used instead of the engine's InventoryItemComponent on our simple items (boots, grenade)
class SKV_ClothingItemInventoryComponentClass : InventoryItemComponentClass
{
}

class SKV_ClothingItemInventoryComponent : InventoryItemComponent
{
	//------------------------------------------------------------------------------------------------
	override protected void OnPlacedOnGround()
	{
		SKV_ClothingGroundSnap.Snap(GetOwner());
	}
}
