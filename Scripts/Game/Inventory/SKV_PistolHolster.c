[ComponentEditorProps(category: "Skovmark/Inventory", description: "Shows the soldier's pistol in this holster while it is not in his hands")]
class SKV_PistolHolsterComponentClass : ScriptComponentClass
{
}

//! Skovmark: the game hides a pistol as soon as it leaves the hands. While it is hidden, this puts a copy of its model in the holster.
//! Looks only: the real pistol is never touched, every machine does this for itself and nothing is sent over the network.
class SKV_PistolHolsterComponent : ScriptComponent
{
	[Attribute("Spine3", desc: "Bone of the soldier that carries the holster")]
	protected string m_sBone;

	[Attribute("0 0 0", desc: "Place of the pistol's origin, seen from the bone (m)")]
	protected vector m_vPosition;

	[Attribute("0 -1 0", desc: "Where the muzzle points, seen from the bone")]
	protected vector m_vMuzzle;

	[Attribute("0 0 1", desc: "Where the top of the pistol points, seen from the bone")]
	protected vector m_vTop;

	[Attribute("0.175", desc: "Longest pistol that fits in (m). A longer one stays hidden, as in the game.")]
	protected float m_fMaxLength;

	protected static const int CHECK_TIME = 100;	//!< between two looks at the pistol (ms)

	protected IEntity m_Copy;
	protected IEntity m_CopiedPistol;
	protected IEntity m_CopiedMagazine;

	//------------------------------------------------------------------------------------------------
	override void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);

		// nobody looks at a dedicated server, and there is no game in the editor
		if (System.IsConsoleApp() || !GetGame().InPlayMode())
			return;

		// not a frame event: an item sent by the server may never get one on the players' machines
		GetGame().GetCallqueue().CallLater(CheckPistol, CHECK_TIME, true, owner);
	}

	//------------------------------------------------------------------------------------------------
	override void OnDelete(IEntity owner)
	{
		if (GetGame() && GetGame().GetCallqueue())
			GetGame().GetCallqueue().Remove(CheckPistol);

		RemoveCopy();
		super.OnDelete(owner);
	}

	//------------------------------------------------------------------------------------------------
	protected void CheckPistol(IEntity owner)
	{
		if (!owner)
			return;

		ChimeraCharacter soldier = GetSoldier(owner);
		IEntity pistol = GetPistol(soldier);

		// visible means in the hands, or on its way there or back
		if (!pistol || (pistol.GetFlags() & EntityFlags.VISIBLE) || !Fits(pistol))
		{
			RemoveCopy();
			return;
		}

		if (m_Copy && m_CopiedPistol == pistol && m_CopiedMagazine == GetMagazine(pistol) && m_Copy.GetParent() == soldier)
			return;

		RemoveCopy();
		CreateCopy(soldier, pistol);
	}

	//------------------------------------------------------------------------------------------------
	//! The soldier who wears the holster, null while it lies on the ground or in a box
	protected ChimeraCharacter GetSoldier(IEntity owner)
	{
		IEntity parent = owner.GetParent();
		while (parent)
		{
			ChimeraCharacter soldier = ChimeraCharacter.Cast(parent);
			if (soldier)
				return soldier;

			parent = parent.GetParent();
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	protected IEntity GetPistol(ChimeraCharacter soldier)
	{
		if (!soldier)
			return null;

		BaseWeaponManagerComponent weaponManager = BaseWeaponManagerComponent.Cast(soldier.FindComponent(BaseWeaponManagerComponent));
		if (!weaponManager)
			return null;

		array<WeaponSlotComponent> slots = {};
		weaponManager.GetWeaponsSlots(slots);
		foreach (WeaponSlotComponent slot : slots)
		{
			if (slot.GetWeaponSlotType() == "secondary" && slot.GetWeaponEntity())
				return slot.GetWeaponEntity();
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	protected IEntity GetMagazine(IEntity pistol)
	{
		BaseWeaponComponent weapon = BaseWeaponComponent.Cast(pistol.FindComponent(BaseWeaponComponent));
		if (!weapon)
			return null;

		BaseMagazineComponent magazine = weapon.GetCurrentMagazine();
		if (!magazine)
			return null;

		return magazine.GetOwner();
	}

	//------------------------------------------------------------------------------------------------
	protected bool Fits(IEntity pistol)
	{
		vector mins, maxs;
		pistol.GetBounds(mins, maxs);
		return maxs[2] - mins[2] <= m_fMaxLength;
	}

	//------------------------------------------------------------------------------------------------
	protected void CreateCopy(ChimeraCharacter soldier, IEntity pistol)
	{
		if (!soldier.GetAnimation() || !pistol.GetVObject())
			return;

		TNodeId bone = soldier.GetAnimation().GetBoneIndex(m_sBone);
		if (bone == -1)
			return;

		m_CopiedPistol = pistol;
		m_CopiedMagazine = GetMagazine(pistol);
		m_Copy = CreateModel(pistol);

		vector mat[4];
		mat[2] = m_vMuzzle.Normalized();
		mat[0] = (m_vTop * mat[2]).Normalized();
		mat[1] = mat[2] * mat[0];
		mat[3] = m_vPosition;
		soldier.AddChild(m_Copy, bone);
		m_Copy.SetLocalTransform(mat);

		if (!m_CopiedMagazine || !m_CopiedMagazine.GetVObject())
			return;

		// the magazine sits in the copy as it sits in the pistol
		vector pistolMat[4], magazineMat[4];
		pistol.GetWorldTransform(pistolMat);
		m_CopiedMagazine.GetWorldTransform(magazineMat);
		Math3D.MatrixInvMultiply4(pistolMat, magazineMat, mat);

		IEntity magazineCopy = CreateModel(m_CopiedMagazine);
		m_Copy.AddChild(magazineCopy, -1);
		magazineCopy.SetLocalTransform(mat);
	}

	//------------------------------------------------------------------------------------------------
	//! An entity with the same model and nothing else
	protected IEntity CreateModel(IEntity source)
	{
		EntitySpawnParams params = new EntitySpawnParams();
		source.GetWorldTransform(params.Transform);
		IEntity model = GetGame().SpawnEntity(GenericEntity, source.GetWorld(), params);
		model.SetObject(source.GetVObject(), string.Empty);
		model.SetFlags(EntityFlags.VISIBLE);
		return model;
	}

	//------------------------------------------------------------------------------------------------
	protected void RemoveCopy()
	{
		m_CopiedPistol = null;
		m_CopiedMagazine = null;
		if (m_Copy)
			SCR_EntityHelper.DeleteEntityAndChildren(m_Copy);

		m_Copy = null;
	}
}
