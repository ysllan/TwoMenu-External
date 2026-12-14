#pragma once

#include "Offsets.hpp"
#include "GTADefines.hpp"

#include <Framework/Framework.hpp>
#include <vector>
#include <thread>
#include <chrono>
 
namespace Cheat
{
	namespace Shellcode
	{
		uint64_t Execute(std::vector<uint8_t> bytes);
	}

	enum  WeaponFlag : int {
		CarriedInHand = 0,                                // Carregada na mão
		Automatic = 1,                                    // Arma automática
		Silenced = 2,                                     // Possui silenciador
		FirstPersonScope = 3,                             // Mira em primeira pessoa
		ArmourPenetrating = 4,                            // Penetra colete
		ApplyBulletForce = 5,                             // Aplica força da bala
		Gun = 6,                                          // É uma arma de fogo
		CanLockonOnFoot = 7,                              // Pode travar mira a pé
		CanLockonInVehicle = 8,                           // Pode travar mira no veículo
		Homing = 9,                                       // Projétil teleguiado
		CanFreeAim = 10,                                  // Permite mira livre
		Heavy = 11,                                       // Arma pesada
		TwoHanded = 12,                                   // Usa duas mãos
		Launched = 13,                                    // É lançada (foguete/granada)
		MeleeBlade = 14,                                  // Arma branca cortante
		MeleeClub = 15,                                   // Arma branca contundente
		AnimReload = 16,                                  // Animação de recarga
		AnimCrouchFire = 17,                              // Animação atirar agachado
		CreateVisibleOrdnance = 18,                       // Cria ordenança visível
		TreatAsOneHandedInCover = 19,                     // Uma mão na cobertura
		Thrown = 21,                                      // Arremessável
		Bomb = 22,                                        // Bomba
		UsableOnFoot = 23,                                // Usável a pé
		UsableUnderwater = 24,                            // Usável na água
		UsableClimbing = 25,                              // Usável escalando
		UsableInCover = 26,                               // Usável em cobertura
		AllowEarlyExitFromFireAnimAfterBulletFired = 27,  // Cancelar anim após tiro
		DisableRightHandIk = 28,                          // Desativa IK mão direita
		DisableLeftHandIkInCover = 29,                    // Desativa IK mão esquerda cover
		DontSwapWeaponIfNoAmmo = 30,                      // Não trocar se sem munição
		DoesRevivableDamage = 32,                         // Dano revivível
		NoFriendlyFireDamage = 33,                        // Sem fogo amigo
		Detonator = 34,                                   // Detonador
		DisplayRechargeTimeHUD = 35,                      // Mostrar tempo recarga HUD
		OnlyFireOneShot = 36,                             // Apenas um tiro
		OnlyFireOneShotPerTriggerPress = 37,              // Um tiro por clique
		UseLegDamageVoice = 38,                           // Voz de dano na perna
		CanBeFiredLikeGun = 40,                           // Dispara como arma
		OnlyAllowFiring = 41,                             // Apenas permite atirar
		NoLeftHandIK = 42,                                // Sem IK mão esquerda
		NoLeftHandIKWhenBlocked = 43,                     // Sem IK mão esq. bloqueado
		Vehicle = 46,                                     // Arma de veículo
		EnforceAimingRestrictions = 47,                   // Forçar restrições de mira
		ForceEjectShellAfterFiring = 48,                  // Forçar ejeção de cápsula
		NonViolent = 49,                                  // Não violenta
		NonLethal = 50,                                   // Não letal
		Scary = 51,                                       // Assustadora (peds fogem)
		AllowCloseQuarterKills = 52,                      // Permite kills corpo a corpo
		DisablePlayerBlockingInMP = 53,                   // Desativa bloqueio player MP
		StaticReticulePosition = 54,                      // Retícula estática
		CanPerformArrest = 55,                            // Pode prender
		AllowMeleeIntroAnim = 57,                         // Anim intro melee
		ManualDetonation = 58,                            // Detonação manual
		SuppressGunshotEvent = 59,                        // Suprimir evento de tiro
		HiddenFromWeaponWheel = 60,                       // Oculto na roda de armas
		AllowDriverLockOnToAmbientPeds = 61,              // Motorista trava em peds
		NeedsGunCockingInCover = 62,                      // Precisa engatilhar no cover
		ThrowOnly = 63,                                   // Apenas arremesso
		NoAutoRunWhenFiring = 64,                         // Não correr auto ao atirar
		DisableIdleVariations = 65,                       // Desativa variações idle
		HasLowCoverReloads = 66,                          // Recarga em cover baixo
		HasLowCoverSwaps = 67,                            // Troca em cover baixo
		DontBreakRopes = 68,                              // Não quebra cordas
		CookWhileAiming = 69,                             // "Cozinha" granada mirando
		UseLeftHandIkWhenAiming = 70,                     // Usa IK mão esq mirando
		DropWhenCooked = 71,                              // Solta quando cozida
		NotAWeapon = 72,                                  // Não é arma
		RemoveEarlyWhenEnteringVehicles = 73,             // Remove ao entrar veic
		DontBlendFireOutro = 74,                          // Não misturar anim final tiro
		DiscardWhenOutOfAmmo = 75,                        // Descarta sem munição
		DelayedFiringAfterAutoSwap = 76,                  // Delay tiro após troca auto
		EnforceFiringAngularThreshold = 77,               // Forçar angulo de tiro
		ForcesActionMode = 78,                            // Força modo ação
		CreatesAPotentialExplosionEventWhenFired = 79,    // Cria evento explosão
		CreateBulletExplosionWhenOutOfTime = 80,          // Explode bala se tempo acabar
		DelayedFiringAfterAutoSwapPreviousWeapon = 81,    // Delay tiro troca anterior
		DisableCombatRoll = 82,                           // Desativa rolamento
		NoWheelStats = 83,                                // Sem status na roda
		ProcessGripAnim = 84,                             // Processar anim de pegada
		DisableStealth = 85,                              // Desativa furtividade
		DangerousLookingMeleeWeapon = 86,                 // Melee perigoso visualmente
		QuitTransitionToIdleIntroOnWeaponChange = 87,     // Sair transição idle na troca
		DisableLeftHandIkWhenOnFoot = 88,                 // Desativa IK mão esq a pé
		IgnoreHelmets = 89,                               // Ignora capacetes
		Rpg = 90,                                         // É RPG
		NoAmmoDisplay = 91,                               // Não mostra munição
		TorsoIKForWeaponBlock = 92,                       // IK Tronco para bloqueio
		LongWeapon = 93,                                  // Arma longa
		AssistedAimVehicleWeapon = 97,                    // Mira assistida veiculo
		CanBlowUpVehicleAtZeroBodyHealth = 98,            // Explode carro 0 vida
		IgnoreAnimReloadRateModifiers = 99,               // Ignora mod. vel. recarga
		DisableIdleAnimationFilter = 100,                 // Desativa filtro anim idle
		HomingToggle = 103,                               // Alternar teleguiado
		ApplyVehicleDamageToEngine = 104,                 // Dano vai pro motor
		Turret = 105,                                     // É torreta
		DisableAimAngleChecksForReticule = 106,           // Desativa checagem angulo mira
		AllowMovementDuringFirstPersonScope = 107,        // Move mirando 1ª pessoa
		DriveByMPOnly = 108,                              // Driveby só MP
		CreateWeaponWithNoModel = 110,                    // Cria sem modelo
		RemoveWhenUnequipped = 111,                       // Remove ao desequipar
		BlockAmbientIdles = 112,                          // Bloqueia idles ambiente
		NotUnarmed = 113,                                 // Não é desarmado
		UseFPSAimIK = 114,                                // Usa IK mira FPS
		DisableFPSScope = 115,                            // Desativa mira FPS
		DisableFPSAimForScope = 116,                      // Desativa mira p/ scope FPS
		EnableFPSRNGOnly = 117,                           // Apenas RNG FPS
		EnableFPSIdleOnly = 118,                          // Apenas Idle FPS
		MeleeHatchet = 119,                               // Machadinha
		UseAlternateFPDrivebyClipset = 120,               // Anim alternativa driveby FP
		AttachFPSLeftHandIKToRight = 121,                 // Anexa IK esq na dir FPS
		OnlyUseAimingInfoInFPS = 122,                     // Só info mira em FPS
		UseFPSAnimatedRecoil = 123,                       // Recuo animado FPS
		UseFPSSecondaryMotion = 124,                      // Movimento secundário FPS
		HasFPSProjectileWeaponAnims = 125,                // Anims projétil FPS
		AllowMeleeBlock = 126,                            // Permite bloqueio melee
		DontPlayDryFireAnim = 127,                        // Sem anim tiro seco
		SwapToUnarmedWhenOutOfThrownAmmo = 128,           // Troca p/ mão se acabar bomba
		PlayOutOfAmmoAnim = 129,                          // Toca anim sem munição
		DisableIdleAnimationFilterWhenReloading = 130,    // Sem filtro idle recarregando
		OnFootHoming = 131,                               // Teleguiado a pé
		DamageCausesDisputes = 132,                       // Dano causa disputas
		UsePlaneExplosionDamageCapInMP = 133,             // Limite dano explosão avião MP
		FPSOnlyExitFireAnimAfterRecoilEnds = 134,         // FPS sai tiro após recuo
		SkipVehiclePetrolTankDamage = 135,                // Pula dano tanque gasolina
		DontAutoSwapOnPickUp = 136,                       // Não troca ao pegar
		DisableTorsoIKAboveAngleThreshold = 137,          // Desativa IK tronco acima angulo
		MeleeFist = 138,                                  // Punhos
		NotAllowedForDriveby = 139,                       // Proibido driveby
		AttachReloadObjectToRightHand = 140,              // Objeto recarga mão direita
		CanBeAimedLikeGunWithoutFiring = 141,             // Mira como arma sem atirar
		MeleeMachete = 142,                               // Machete
		HideReticule = 143,                               // Esconder retícula
		UseHolsterAnimation = 144,                        // Anim coldre
		BlockFirstPersonStateTransitionWhileFiring = 145, // Bloqueia transição FP atirando
		ForceFullFireAnimation = 146,                     // Força anim completa tiro
		DisableLeftHandIkInDriveby = 147,                 // Desativa IK esq driveby
		CanUseInVehMelee = 148,                           // Melee em veículo
		UseVehicleWeaponBoneForward = 149,                // Osso arma veículo frente
		UseManualTargetingMode = 150,                     // Mira manual
		IgnoreTracerVfxMuzzleDirectionCheck = 151,        // Ignora direção traçante
		IgnoreHomingCloseThresholdCheck = 152,            // Ignora limite perto teleguiado
		LockOnRequiresAim = 153,                          // Travar requer mirar
		DisableCameraPullAround = 154,                    // Desativa puxada camera
		VehicleChargedLaunch = 155,                       // Lançamento carregado veic
		ForcePedAsFiringEntity = 156,                     // Força ped como entidade atiradora
		FiringEntityIgnoresExplosionDamage = 157          // Atirador ignora explosão
	};

	class CNetObject
	{
	private:
		uint64_t GetLocalNet()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + 0xD0);
		}

	public:
		uint8_t GetOwnerId()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint8_t>((uint64_t)this + 0x4B);
		}

		uint8_t GetPeerId()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint8_t>((uint64_t)this + 0x4A);
		}

		uint16_t GetFlags()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint16_t>((uint64_t)this + 0x4C);
		}

		bool IsGhosted()
		{
			uint64_t localNet = GetLocalNet();
			if (!localNet) return false;

			uint8_t flags = Framework::Memory::ReadMemory<uint8_t>(localNet + 0x1C5);
			return (flags & 0x40) != 0;
		}

		void SetGhosted(bool state)
		{
			uint64_t localNet = GetLocalNet();
			if (!localNet) return;

			uint8_t flags = Framework::Memory::ReadMemory<uint8_t>(localNet + 0x1C5);
			if (state)
				flags |= 0x40;
			else
				flags &= ~0x40;

			Framework::Memory::WriteMemory<uint8_t>(localNet + 0x1C5, flags);
		}

		void SetInvisible(bool state)
		{
			uint64_t localNet = GetLocalNet();
			if (!localNet) return;
			Framework::Memory::WriteMemory<uint8_t>(localNet + 0xD1, state ? 0 : 1);
		}

		uint8_t GetInvisible()
		{
			uint64_t localNet = GetLocalNet();
			if (!localNet) return 0;
			return Framework::Memory::ReadMemory<uint8_t>(localNet + 0xD1);
		}
	};

	class CHandlingData {
	public:
		uint64_t qword0;
		uint32_t m_model_hash;
		float m_mass; // 0x000C
		float m_initial_drag_coeff; // 0x0010
		float m_downforce_multiplier; // 0x0014
		float m_popup_light_rotation; // 0x0018
		char pad_001C[4]; // 0x001C
		Vector3D m_centre_of_mass; // 0x0020
		char pad_002C[4];
		Vector3D m_inertia_mult; // 0x0030
		char pad_003C[4];
		float m_buoyancy; // 0x0040
		float m_drive_bias_rear; // 0x0044
		float m_drive_bias_front; // 0x0048
		float m_acceleration; // 0x004C
		uint8_t m_initial_drive_gears; // 0x0050
		char pad_0051[3];
		float m_drive_inertia; // 0x0054
		float m_upshift; // 0x0058
		float m_downshift; // 0x005C
		float m_initial_drive_force; // 0x0060
		float m_drive_max_flat_velocity; // 0x0064
		float m_initial_drive_max_flat_vel; // 0x0068
		float m_brake_force; // 0x006C
		char pad_0070[4];
		float m_brake_bias_front; // 0x0074
		float m_brake_bias_rear; // 0x0078
		float m_handbrake_force; // 0x007C
		float m_steering_lock; // 0x0080
		float m_steering_lock_ratio; // 0x0084
		float m_traction_curve_max; // 0x0088
		float m_traction_curve_lateral; // 0x008C
		float m_traction_curve_min; // 0x0090
		float m_traction_curve_ratio; // 0x0094
		float m_curve_lateral; // 0x0098
		float m_curve_lateral_ratio; // 0x009C
		float m_traction_spring_delta_max; // 0x00A0
		float m_traction_spring_delta_max_ratio; // 0x00A4
		float m_low_speed_traction_loss_mult; // 0x00A8
		float m_camber_stiffness; // 0x00AC
		float m_traction_bias_front; // 0x00B0
		float m_traction_bias_rear; // 0x00B4
		float m_traction_loss_mult; // 0x00B8
		float m_suspension_force; // 0x00BC
		float m_suspension_comp_damp; // 0x00C0
		float m_suspension_rebound_damp; // 0x00C4
		float m_suspension_upper_limit; // 0x00C8
		float m_suspension_lower_limit; // 0x00CC
		float m_suspension_raise; // 0x00D0
		float m_suspension_bias_front; // 0x00D4
		float m_suspension_bias_rear; // 0x00D8
		float m_anti_rollbar_force; // 0x00DC
		float m_anti_rollbar_bias_front; // 0x00E0
		float m_anti_rollbar_bias_rear; // 0x00E4
		float m_roll_centre_height_front; // 0x00E8
		float m_roll_centre_height_rear; // 0x00EC
		float m_collision_damage_mult; // 0x00F0
		float m_weapon_damamge_mult; // 0x00F4
		float m_deformation_mult; // 0x00F8
		float m_engine_damage_mult; // 0x00FC
		float m_petrol_tank_volume; // 0x0100
		float m_oil_volume; // 0x0104
		char pad_0108[4];
		Vector3D m_seat_offset_dist; // 0x010C
		uint32_t m_monetary_value; // 0x0118
		char pad_011C[8];
		uint32_t m_model_flags; // 0x0124
		uint32_t m_handling_flags; // 0x0128
		uint32_t m_damage_flags; // 0x012C
		char pad_0130[12];
		uint32_t m_ai_handling_hash; // 0x013C
		char pad_140[24];
	};

	class CVehicleSeatManager
	{
	public:
		uint64_t GetPedInSeat(int Index)
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + (Index * 0x8));
		}

		int GetNumSeats()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint8_t>((uint64_t)this + 0x20);
		}
	};

	class CVehicle
	{
	public:
		CVehicleSeatManager* GetSeatManager()
		{
			if (!this) return nullptr;
			return (CVehicleSeatManager*)((uint64_t)this + Offsets::SeatManager);
		}

		CNetObject* pNetObject()
		{
			if (!this) return nullptr;
			return (CNetObject*)Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + 0xD0);
		}

		int GetHandle()
		{
			if (!this || !Offsets::PointerToHandle) return 0;

			uint64_t entityAddress = reinterpret_cast<uint64_t>(this);
			uint64_t funcAddress = Offsets::PointerToHandle;

			std::vector<uint8_t> bytes;

			bytes.insert(bytes.end(), { 0x48, 0x83, 0xEC, 0x28 });

			bytes.insert(bytes.end(), { 0x48, 0xB9 });
			uint8_t* pRcx = (uint8_t*)&entityAddress;
			for (int i = 0; i < 8; i++) bytes.push_back(pRcx[i]);

			bytes.insert(bytes.end(), { 0x48, 0xB8 });
			uint8_t* pRax = (uint8_t*)&funcAddress;
			for (int i = 0; i < 8; i++) bytes.push_back(pRax[i]);

			bytes.insert(bytes.end(), { 0xFF, 0xD0 });
			bytes.insert(bytes.end(), { 0x48, 0x83, 0xC4, 0x28 });
			bytes.push_back(0xC3);

			return static_cast<int>(Shellcode::Execute(bytes));
		}

		uint64_t GetWheelsPtr()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + Offsets::WheelsPtr);
		}

		int GetNumWheels()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<int>((uint64_t)this + Offsets::NumWheels);
		}

		uint64_t GetHandlingData()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + Offsets::Handling);
		}
		uint64_t GetModelInfo()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + 0x20); // Corrigido cast
		}

		bool HasControlExternal(uint8_t localId)
		{
			if (!this) return false;
			CNetObject* net = pNetObject();
			if (!net) return true;
			return net->GetOwnerId() == localId;
		}

		void ForceControlExternal(uint8_t localId)
		{
			if (!this) return;
			CNetObject* net = pNetObject();
			if (!net) return;
			Framework::Memory::WriteMemory<uint8_t>((uintptr_t)net + 0x4A, localId);
			Framework::Memory::WriteMemory<uint8_t>((uintptr_t)net + 0x4B, localId);
			uint16_t currentFlags = net->GetFlags();
			Framework::Memory::WriteMemory<uint16_t>((uintptr_t)net + 0x4C, currentFlags | 4);
		}

		uint64_t GetColor()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + 0x48); // Corrigido cast
		}

		uint64_t GetNavigation()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + 0x30); // Corrigido cast
		}

		Vector3D GetCoordinate()
		{
			if (!this) return Vector3D{ 0,0,0 };
			return Framework::Memory::ReadMemory<Vector3D>((uint64_t)this + 0x90); // Corrigido cast
		}

		uint64_t GetDriver()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + Offsets::VehicleDriver); // Corrigido cast
		}

		void StartVehicleEngine()
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + Offsets::VehicleState, (BYTE)0x17); // Corrigido cast
		}

		float GetGravity()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + 0x0C8C);
		}

		void SetGravity(float Value)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<float>((uint64_t)this + 0x0C8C, Value);
		}

		void StopVehicleEngine()
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + Offsets::VehicleState, (BYTE)0x01); // Corrigido cast
		}

		void SetBrakeForce(float BrakeForce)
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return;
			Framework::Memory::WriteMemory<float>(handling + 0x6C, BrakeForce);
		}

		void SetAcceleration(float Acceleration)
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return;
			Framework::Memory::WriteMemory<float>(handling + 0x4C, Acceleration);
		}

		void SetSteeringWhellAngle(float Angle)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + Offsets::SteeringAngle, (float)Angle); // Corrigido cast
		}

		void SetDriver(uint64_t NewDriver)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + Offsets::VehicleDriver, NewDriver); // Corrigido cast
		}

		int GetLockState()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<unsigned int>((uint64_t)this + Offsets::DoorLock); // Corrigido cast
		}

		void FixVehicle()
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + Offsets::VehicleState, (BYTE)0x17); // Corrigido cast
		}

		void SetLockState(eCarLockState NewState)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + Offsets::DoorLock, (unsigned int)NewState); // Corrigido cast
		}

		void SetVehicleColor(bool IsPrimary, int R, int G, int B)
		{
			if (!this) return;
			uint64_t ColorPtr = GetColor();
			if (!ColorPtr) return;
			uint64_t VisSettings = Framework::Memory::ReadMemory<uint64_t>(ColorPtr + 0x20);
			if (!VisSettings) return;
			if (IsPrimary)
			{
				Framework::Memory::WriteMemory<uint8_t>(VisSettings + 0xA4, (uint8_t)R);
				Framework::Memory::WriteMemory<uint8_t>(VisSettings + 0xA5, (uint8_t)G);
				Framework::Memory::WriteMemory<uint8_t>(VisSettings + 0xA6, (uint8_t)B);
			}
			else
			{
				Framework::Memory::WriteMemory<uint8_t>(VisSettings + 0xA8, (uint8_t)R);
				Framework::Memory::WriteMemory<uint8_t>(VisSettings + 0xA9, (uint8_t)G);
				Framework::Memory::WriteMemory<uint8_t>(VisSettings + 0xAA, (uint8_t)B);
			}
		}

		void SetGodMode(bool Toggle)
		{
			if (!this) return;
			uint32_t InvulnFlags = Framework::Memory::ReadMemory<uint32_t>((uint64_t)this + 0x188);
			const uint32_t Mask = (1u << 8) | (1u << 9);
			if (Toggle) InvulnFlags |= Mask;
			else InvulnFlags &= ~Mask;

			Framework::Memory::WriteMemory((uint64_t)this + 0x188, InvulnFlags);
			Framework::Memory::WriteMemory<uint8_t>((uint64_t)this + 0x189, Toggle ? 1 : 0);

			// Correção: Agora usa o offset da struct CHandlingData para alterar a deformação do veículo
			uint64_t pHandling = GetHandlingData();
			if (pHandling) {
				Framework::Memory::WriteMemory<float>(pHandling + offsetof(CHandlingData, m_deformation_mult), Toggle ? 0.0f : 1.0f);
			}

			if (Toggle) Framework::Memory::WriteMemory<uint8_t>((uint64_t)this + 0x096B, 0);
		}

		float GetHealth()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + Offsets::VehicleEngineHealth);
		}

		void SetHealth(float Health)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(this + 0x280, Health);
		}

		void SetDoorLock(int Lock)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(this + Offsets::DoorLock, Lock);
		}

		bool Is_Locked()
		{
			if (!this) return false;
			uint32_t m_door_lock_status = Framework::Memory::ReadMemory<uint32_t>((uint64_t)this + Offsets::DoorLock);
			return m_door_lock_status != CARLOCK_UNLOCKED;
		}

		bool Has_Driver()
		{
			if (!this) return false;
			return Framework::Memory::ReadMemory<uint32_t>((uint64_t)this + 0xC98);
		}

		// Engine-only health (motor health)
		float GetEngineHealth()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + 0x844);
		}

		void SetEngineHealth(float Health)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<float>((uint64_t)this + 0x844, Health);
		}

		// Tanks health and explosion control
		void SetPetrolTankHealth(float Health)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<float>((uint64_t)this + 0x8A0, Health);
		}

		void SetOilTankHealth(float Health)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<float>((uint64_t)this + 0x8A4, Health);
		}

		void SetWaterTankHealth(float Health)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<float>((uint64_t)this + 0x8A8, Health);
		}

		void SetNeverExplode(bool Enable)
		{
			if (!this) return;
			// 0x00 to never explode as provided; non-zero to default behavior
			Framework::Memory::WriteMemory<uint8_t>((uint64_t)this + 0x975, Enable ? 0x00 : 0x01);
		}

		void set_acceleration_t1(float acceleration)
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return;
			Framework::Memory::WriteMemory<float>(handling + 0x90, acceleration);
		}

		void set_acceleration_t2(float acceleration)
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return;
			Framework::Memory::WriteMemory<float>(handling + 0x4C, acceleration);
		}

		void set_acceleration_t3(float acceleration)
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return;
			Framework::Memory::WriteMemory<float>(handling + 0x6C, acceleration);
		}

		void set_acceleration_t4(float acceleration)
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return;
			Framework::Memory::WriteMemory<float>(handling + 0x14, acceleration);
		}

		uint64_t Get_Acceleration_t1()
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return 0;
			return static_cast<uint64_t>(Framework::Memory::ReadMemory<float>(handling + 0x90));
		}

		uint64_t Get_Acceleration_t2()
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return 0;
			return static_cast<uint64_t>(Framework::Memory::ReadMemory<float>(handling + 0x4C));
		}

		uint64_t Get_Acceleration_t3()
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return 0;
			return static_cast<uint64_t>(Framework::Memory::ReadMemory<float>(handling + 0x6C));
		}

		uint64_t Get_Acceleration_t4()
		{
			uint64_t handling = GetHandlingData();
			if (!handling) return 0;
			return static_cast<uint64_t>(Framework::Memory::ReadMemory<float>(handling + 0x14));
		}

		Vector3D GetModelBoundsMin()
		{
			uint64_t modelInfo = GetModelInfo();
			if (!modelInfo) return { 0,0,0 };
			return Framework::Memory::ReadMemory<Vector3D>(modelInfo + 0x30);
		}

		Vector3D GetModelBoundsMax()
		{
			uint64_t modelInfo = GetModelInfo();
			if (!modelInfo) return { 0,0,0 };
			return Framework::Memory::ReadMemory<Vector3D>(modelInfo + 0x40);
		}

		Vector3D GetRightVector() {
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x60);
		}

		Vector3D GetForwardVector() {
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x70);
		}

		Vector3D GetUpVector() {
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x80);
		}


	};

	class CPlayerInfo
	{
	public:
		int GetPlayerID()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<int>(this + Offsets::PlayerNetID);
		}

		float GetSpeed()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<float>(this + Offsets::SpeedModifier);
		}

		void SetSpeed(float NewSpeed)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(this + Offsets::SpeedModifier, NewSpeed);
		}

		void SetStamina(float Stamina)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(this + 0xCF0, Stamina);
		}
	};

	class CWeaponInfo
	{
	public:
		std::string GetWeaponName()
		{
			if (!this) return "";
			return Framework::Memory::ReadProcessMemoryString(Framework::Memory::ReadMemory<uint64_t>(this + 0x05F0), 256);
		}

		bool HasWeaponFlag(WeaponFlag Flag)
		{
			int v1 = (int)Flag;
			if (!this || v1 > 0x1CA) return false;
			auto v2 = 1 << (v1 & 0x1F);
			auto v3 = v1 >> 5;
			auto v4 = (uint64_t)this + 0x8C8 + (4 * v3);
			auto v5 = Framework::Memory::ReadMemory<uint32_t>(v4);
			return (v2 & v5) != 0;
		}

		void SetWeaponFlag(WeaponFlag Flag, bool Value)
		{
			int v1 = (int)Flag;
			if (!this || v1 > 0x1CA) return;
			auto v2 = 1 << (v1 & 0x1F);
			auto v3 = v1 >> 5;
			auto v4 = (uint64_t)this + 0x8C8 + (4 * v3);
			auto v5 = Framework::Memory::ReadMemory<uint32_t>(v4);
			if (Value != ((v2 & v5) != 0)) {
				auto v6 = v2 & (v5 ^ -(int32_t)(Value ? 1 : 0));
				v5 ^= v6;
				Framework::Memory::WriteMemory<uint32_t>(v4, v5);
			}
		}

		float GetRecoil()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + Offsets::Recoil);
		}

		void SetRecoil(float NewRecoil)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + Offsets::Recoil, NewRecoil);
		}

		float GetSpread()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + Offsets::Spread);
		}

		void SetSpread(float NewSpread)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + Offsets::Spread, NewSpread);
		}

		float GetMeleeWeaponDamageMult()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + 0x0D78);
		}

		void SetMeleeWeaponDamageMult(float Value)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + 0x0D78, Value);
		}

		float GetWeaponRange()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + 0x028C);
		}

		void SetWeaponRange(float Value)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + 0x028C, Value);
		}

		float GetBulletSpeed()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + 0x011C);
		}

		void SetBulletSpeed(float Value)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + 0x011C, Value);
		}

		uint32_t GetBulletsInBatch()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint32_t>((uint64_t)this + 0x0120);
		}

		void SetBulletsInBatch(uint32_t Value)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + 0x0120, Value);
		}

		float GetCameraFov()
		{
			if (!this) return 0.0f;
			return Framework::Memory::ReadMemory<float>((uint64_t)this + 0x02FC);
		}

		void SetCameraFov(float Value)
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + 0x02FC, Value);
		}
	};

	class CWeapon
	{
	public:
		void SetTintIndex(int Index)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<int>((uintptr_t)this + 0x5C, Index);
		}
	};

	class CWeaponManager
	{
	public:
		CWeaponInfo* GetWeaponInfo()
		{
			if (!this) return 0;
			return (CWeaponInfo*)Framework::Memory::ReadMemory<uint64_t>(this + 0x20);
		}

		CWeapon* GetWeaponObject()
		{
			if (!this) return 0;
			return (CWeapon*)Framework::Memory::ReadMemory<uint64_t>(this + 0x78);
		}
	};

	class CPed
	{
	public:
		CNetObject* pNetObject()
		{
			if (!this) return nullptr;
			return (CNetObject*)Framework::Memory::ReadMemory<uint64_t>((uintptr_t)this + 0xD0);
		}

		int GetHandle()
		{
			if (!this || !Offsets::PointerToHandle) return 0;

			uint64_t entityAddress = reinterpret_cast<uint64_t>(this);
			uint64_t funcAddress = Offsets::PointerToHandle;

			std::vector<uint8_t> bytes;

			bytes.insert(bytes.end(), { 0x48, 0x83, 0xEC, 0x28 });

			bytes.insert(bytes.end(), { 0x48, 0xB9 });
			uint8_t* pRcx = (uint8_t*)&entityAddress;
			for (int i = 0; i < 8; i++) bytes.push_back(pRcx[i]);

			bytes.insert(bytes.end(), { 0x48, 0xB8 });
			uint8_t* pRax = (uint8_t*)&funcAddress;
			for (int i = 0; i < 8; i++) bytes.push_back(pRax[i]);

			bytes.insert(bytes.end(), { 0xFF, 0xD0 });
			bytes.insert(bytes.end(), { 0x48, 0x83, 0xC4, 0x28 });
			bytes.push_back(0xC3);

			return static_cast<int>(Shellcode::Execute(bytes));
		}

		bool IsTrulyInvisible()
		{
			if (!this) return false;

			CNetObject* net = pNetObject();
			if (net) {
				if (net->GetInvisible() == 0) return true;
				uint8_t localFlags = Framework::Memory::ReadMemory<uint8_t>((uint64_t)net + 0xD3);
				if (localFlags == 0x0 || (localFlags & 0x2)) return true;
			}
			return false;
		}

		CPlayerInfo* GetPlayerInfo()
		{
			if (!this) return 0;
			return (CPlayerInfo*)Framework::Memory::ReadMemory<uint64_t>(this + Offsets::PlayerInfo);
		}

		bool HasControlExternal(uint8_t localId)
		{
			if (!this) return false;
			CNetObject* net = pNetObject();
			if (!net) return true;
			return net->GetOwnerId() == localId;
		}
		void ForceControlExternal(uint8_t localId)
		{
			if (!this) return;
			CNetObject* net = pNetObject();
			if (!net) return;
			Framework::Memory::WriteMemory<uint8_t>((uintptr_t)net + 0x4A, localId);
			Framework::Memory::WriteMemory<uint8_t>((uintptr_t)net + 0x4B, localId);
			uint16_t currentFlags = net->GetFlags();
			Framework::Memory::WriteMemory<uint16_t>((uintptr_t)net + 0x4C, currentFlags | 4);
		}

		void SetNetworkInvisible(bool state)
		{
			CNetObject* net = pNetObject();
			if (!net) return;
			net->SetInvisible(state);
		}

		CVehicle* GetLastVehicle()
		{
			if (!this) return 0;
			return (CVehicle*)Framework::Memory::ReadMemory<uint64_t>(this + Offsets::LastVehicle);
		}

		void SetLastVehicle(CVehicle* Vehicle)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<uint64_t>((uint64_t)this + Offsets::LastVehicle, (uint64_t)Vehicle);
		}

		CWeaponManager* GetWeaponManager()
		{
			if (!this) return 0;
			return (CWeaponManager*)Framework::Memory::ReadMemory<uint64_t>(this + Offsets::WeaponManager);
		}

		uintptr_t GetCPedInventory() {
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uintptr_t>(reinterpret_cast<uintptr_t>(this) + (Offsets::WeaponManager - 8));
		}

		uint64_t GetNavigation()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uintptr_t)this + 0x30);
		}

		uint64_t GetModelInfo()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>(this + 0x20);
		}

		Vector3D GetModelBoundsMin()
		{
			uint64_t modelInfo = GetModelInfo();
			if (!modelInfo) return { 0,0,0 };
			return Framework::Memory::ReadMemory<Vector3D>(modelInfo + 0x30);
		}

		Vector3D GetModelBoundsMax()
		{
			uint64_t modelInfo = GetModelInfo();
			if (!modelInfo) return { 0,0,0 };
			return Framework::Memory::ReadMemory<Vector3D>(modelInfo + 0x40);
		}

		Vector3D GetCoordinate()
		{
			if (!this) return Vector3D{ 0,0,0 };
			return Framework::Memory::ReadMemory<Vector3D>(this + 0x90);
		}

		float GetHealth()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<float>(this + 0x280);
		}
		bool IsDead()
		{
			if (!this) return true;
			return GetHealth() <= 0.0f;
		}
		void SetHealth(float NewHealth)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(this + 0x280, NewHealth);
		}

		void ClearBloodDamage()
		{
			if (!this) return;
			this->SetHealth(200.0f);
		}

		float GetMaxHealth()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<float>(this + Offsets::MaxHealth);
		}

		float GetArmor()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<float>(this + Offsets::Armor);
		}

		void SetArmor(float NewArmor)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(this + Offsets::Armor, NewArmor);
		}

		uint32_t GetPedType()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint32_t>(this + Offsets::EntityType);
		}

		bool IsVisible(uint64_t last_time_seen_stored)
		{
			if (!this) return false;

			// Request Visibility: Set bit 29 at offset 0xC0
			uint32_t original_flags = Framework::Memory::ReadMemory<uint32_t>((uintptr_t)this + 0xC0);
			if (!(original_flags & (1 << 29))) {
				Framework::Memory::WriteMemory<uint32_t>((uintptr_t)this + 0xC0, original_flags | (1 << 29));
			}

			uint64_t ped_Drawhandler = GetDrawHandler();
			if (!ped_Drawhandler) return false;

			// Check via Raycast/Visibility Table using Query ID
			uint32_t query_id = static_cast<uint32_t>(Framework::Memory::ReadMemory<uint8_t>(ped_Drawhandler + 0x2B)) & 0xFF;
			if (query_id > 0 && query_id <= 1000 && Offsets::RaycastTable) {
				uintptr_t of = Offsets::RaycastTable;
				int visibility_value = Framework::Memory::ReadMemory<int>(of + ((query_id - 1) * 0x80) + 0x78);
				return visibility_value > 100;
			}

			// Fallback: Check last time seen comparison
			uint64_t last_time_seen = Framework::Memory::ReadMemory<uint64_t>(ped_Drawhandler + 0x18);
			return last_time_seen > last_time_seen_stored;
		}

		uint64_t GetLastTimeSeen()
		{
			uint64_t drawHandler = GetDrawHandler();
			if (!drawHandler) return 0;
			return Framework::Memory::ReadMemory<uint64_t>(drawHandler + 0x18);
		}

		int GetLastVisibleTime()
		{
			if (!this) return 1;
			return Framework::Memory::ReadMemory<int>((uint64_t)this + 0xDE);
		}

		uint64_t GetDrawHandler()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + 0x48);
		}

		void UpdateFrameFlags(bool SuperJump, bool BeastJump, bool ExplosiveMelee, bool FireAmmo, bool ExplosiveAmmo)
		{
			if (!this) return;
			CPlayerInfo* pInfo = GetPlayerInfo();
			if (!pInfo || !Offsets::FrameFlags) return;
			uint64_t FlagAddress = (uint64_t)pInfo + Offsets::FrameFlags;
			uint32_t Flags = Framework::Memory::ReadMemory<uint32_t>(FlagAddress);
			Flags = SuperJump ? (Flags | (1 << 14)) : (Flags & ~(1 << 14));
			Flags = BeastJump ? (Flags | (1 << 28)) : (Flags & ~(1 << 28));
			Flags = ExplosiveMelee ? (Flags | (1 << 13)) : (Flags & ~(1 << 13));
			Flags = FireAmmo ? (Flags | (1 << 12)) : (Flags & ~(1 << 12));
			Flags = ExplosiveAmmo ? (Flags | (1 << 11)) : (Flags & ~(1 << 11));
			Framework::Memory::WriteMemory(FlagAddress, Flags);
		}

		void SetSwimSpeed(float Speed)
		{
			if (!this) return;
			CPlayerInfo* pPlayerInfo = GetPlayerInfo();
			if (!pPlayerInfo) return;
			Framework::Memory::WriteMemory((uint64_t)pPlayerInfo + 0x01C8, Speed);
		}

		void ForcedAim(bool Toggle)
		{
			if (!this) return;
			uint8_t CurrentVal = Framework::Memory::ReadMemory<uint8_t>(this + 0x1450);
			if (Toggle) CurrentVal |= 0x20;
			else CurrentVal &= ~0x20;
			Framework::Memory::WriteMemory(this + 0x1450, CurrentVal);
		}

		void SetInvencible(bool Toggle)
		{
			if (!this) return;
			uint64_t OldFlag = Framework::Memory::ReadMemory<uint64_t>(this + 0x188);
			Framework::Memory::WriteMemory(this + 0x188, Toggle ? (OldFlag | (1 << 8)) : (OldFlag & ~(1 << 8)));
		}

		void SetGodModeFlag(bool Toggle)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<uint8_t>((uint64_t)this + 0x189, Toggle ? 1 : 0);
		}

		void GodMode(bool Toggle)
		{
			if (!this) return;
			uintptr_t pBase = reinterpret_cast<uintptr_t>(this);
			if (Toggle) {
				uintptr_t godmodeAddr = pBase + 0x188;
				Framework::Memory::WriteMemory<DWORD>(godmodeAddr, 0x1000u);
			}
			else {
				uintptr_t disableAddr = pBase + 0x189;
				Framework::Memory::WriteMemory<bool>(disableAddr, 0);
			}
		}

		bool IsGodMode()
		{
			if (!this) return false;
			return Framework::Memory::ReadMemory<bool>((uint64_t)this + 0x189);
		}

		void invisible(bool Toggle)
		{
			if (!this) return;
			uint8_t value = Toggle ? 0x1 : 0x37;
			Framework::Memory::WriteMemory((uint64_t)this + 0x189, value);
		}

		void Invisible_ON()
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + 0xAC, (uint8_t)0);
		}

		void Invisible_Off()
		{
			if (!this) return;
			Framework::Memory::WriteMemory((uint64_t)this + 0xAC, (uint8_t)1);
		}

		void InfiniteAmmo(bool Toggle)
		{
			if (!this) return;
			uint64_t weapon_manager = Framework::Memory::ReadMemory<uint64_t>((uint64_t)this + Offsets::WeaponManager);
			if (!weapon_manager) return;
			uint64_t weapon_info = Framework::Memory::ReadMemory<uint64_t>(weapon_manager + 0x20);
			if (!weapon_info) return;
			uint64_t ammo_info = Framework::Memory::ReadMemory<uint64_t>(weapon_info + 0x60);
			if (!ammo_info) return;
			uint64_t ammo_count_ptr = Framework::Memory::ReadMemory<uint64_t>(ammo_info + 0x8);
			if (!ammo_count_ptr) return;
			uint64_t ammo_count_actual = Framework::Memory::ReadMemory<uint64_t>(ammo_count_ptr + 0x0);
			if (!ammo_count_actual) return;
			
			Framework::Memory::WriteMemory<int>(ammo_count_actual + 0x18, 999);
		}

		bool IsNPC()
		{
			uint32_t PedType = GetPedType();
			if (!PedType) return false;
			PedType = PedType << 11 >> 25;
			if (PedType != 2) return true;
			return false;
		}

		bool IsAnimal()
		{
			uint32_t PedType = GetPedType();
			if (!PedType) return false;
			PedType = PedType << 11 >> 25;
			if (PedType > 27) return true;
			return false;
		}

		void SetWeaponFlag(WeaponFlag Flag, bool Value)
		{
			CWeaponManager* WeaponManager = GetWeaponManager();
			if (WeaponManager)
			{
				CWeaponInfo* WeaponInfo = WeaponManager->GetWeaponInfo();
				if (WeaponInfo)
				{
					WeaponInfo->SetWeaponFlag(Flag, Value);
				}
			}
		}

		void SetConfigFlag(ePedConfigFlags Flag, bool Value)
		{
			int v1 = (int)Flag;
			if (!this || v1 >= 0x1CA) return;
			auto v2 = 1 << (v1 & 0x1F);
			auto v3 = v1 >> 5;
			auto v4 = (uint64_t)this + 4 * v3 + Offsets::ConfigFlags;
			auto v5 = Framework::Memory::ReadMemory<long>(v4);
			if (Value != ((v2 & v5) != 0))
			{
				auto v6 = v2 & (v5 ^ -(uint8_t)(Value ? 1 : 0));
				v5 ^= v6;
				Framework::Memory::WriteMemory(v4, v5);
			}
		}

		bool HasConfigFlag(ePedConfigFlags Flag)
		{
			int v1 = (int)Flag;
			if (!this || v1 >= 0x1CA) return false;
			auto v2 = 1 << (v1 & 0x1F);
			auto v3 = v1 >> 5;
			auto v4 = (uint64_t)this + 4 * v3 + Offsets::ConfigFlags;
			auto v5 = Framework::Memory::ReadMemory<long>(v4);
			return (v2 & v5) != 0;
		}

		Vector3D GetRightVector() {
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x60);
		}

		Vector3D GetForwardVector() {
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x70);
		}

		Vector3D GetUpVector() {
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x80);
		}

		void SetRightVector(Vector3D Right) {
			if (!this) return;
			Framework::Memory::WriteMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x60, Right);
		}

		void SetForwardVector(Vector3D Forward) {
			if (!this) return;
			Framework::Memory::WriteMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x70, Forward);
		}

		void SetUpVector(Vector3D Up) {
			if (!this) return;
			Framework::Memory::WriteMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x80, Up);
		}

		void SetRotationMatrix(Vector3D Right, Vector3D Forward, Vector3D Up) {
			this->SetRightVector(Right);
			this->SetForwardVector(Forward);
			this->SetUpVector(Up);
		}

		void SetFreeze(bool Toggle)
		{
			if (!this) return;
			uintptr_t pBase = reinterpret_cast<uintptr_t>(this);
			uint32_t currentFlags = Framework::Memory::ReadMemory<uint32_t>(pBase + 0x218);
			if (Toggle) currentFlags |= (1 << 1);
			else currentFlags &= ~(1 << 1);
			Framework::Memory::WriteMemory<uint32_t>(pBase + 0x218, currentFlags);
		}
	};

	class CPedList
	{
	public:
		CPed* Ped(int Index)
		{
			if (!this) return 0;
			return (CPed*)Framework::Memory::ReadMemory<uint64_t>(this + (Index * 0x10));
		}
	};

	class CPedInterface
	{
	public:
		CPedList* PedList()
		{
			if (!this) return 0;
			return (CPedList*)Framework::Memory::ReadMemory<uint64_t>(this + 0x100);
		}

		uint64_t PedMaximum()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>(this + 0x108);
		}
	};

	class CVehicleList
	{
	public:
		CVehicle* Vehicle(int Index)
		{
			if (!this) return 0;
			return (CVehicle*)Framework::Memory::ReadMemory<uint64_t>(this + (Index * 0x10));
		}
	};

	class CVehicleInterface
	{
	public:
		CVehicleList* VehicleList()
		{
			if (!this) return 0;
			return (CVehicleList*)Framework::Memory::ReadMemory<uint64_t>(this + 0x180);
		}

		uint64_t VehicleMaximum()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>(this + 0x188);
		}

		uint64_t VehiclesAtList()
		{
			if (!this) return 0;
			return Framework::Memory::ReadMemory<uint64_t>(this + 0x190);
		}
	};

	class CReplayInterface
	{
	public:
		CVehicleInterface* VehicleInterface()
		{
			if (!this) return 0;
			return (CVehicleInterface*)Framework::Memory::ReadMemory<uint64_t>(this + 0x10);
		}

		CPedInterface* PedInterface()
		{
			if (!this) return 0;
			return (CPedInterface*)Framework::Memory::ReadMemory<uint64_t>(this + 0x18);
		}
	};

	class CCamFollowPedCamera
	{
	public:
		void SetFov(float fov)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<float>(reinterpret_cast<uintptr_t>(this) + 0x30, fov);
		}

		void SetAltitude(float altitude)
		{
			if (!this) return;
			Framework::Memory::WriteMemory<float>(reinterpret_cast<uintptr_t>(this) + 0x88, altitude);
		}

		Vector3D GetViewAngles()
		{
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x40);
		}

		void SetViewAngles(Vector3D Angles)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(reinterpret_cast<uintptr_t>(this) + 0x40, Angles);
		}

		Vector3D GetCrosshairPosition()
		{
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x60);
		}

		void SetCrosshairPosition(Vector3D Position)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(reinterpret_cast<uintptr_t>(this) + 0x60, Position);
		}

		Vector3D GetThirdpersonViewAngles()
		{
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x3d0);
		}

		void SetThirdpersonViewAngles(Vector3D ViewAngles)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(reinterpret_cast<uintptr_t>(this) + 0x3d0, ViewAngles);
		}

		Vector3D GetCameraPosition()
		{
			if (!this) return Vector3D(0, 0, 0);
			return Framework::Memory::ReadMemory<Vector3D>(reinterpret_cast<uintptr_t>(this) + 0x3F0);
		}

		void SetCameraPosition(Vector3D NewPosition)
		{
			if (!this) return;
			Framework::Memory::WriteMemory(reinterpret_cast<uintptr_t>(this) + 0x3F0, NewPosition);
		}
	};

	class CCamGameplayDirector
	{
	public:
		CCamFollowPedCamera* GetFollowPedCamera()
		{
			if (!this) return 0;
			return (CCamFollowPedCamera*)Framework::Memory::ReadMemory<uint64_t>(this + 0x3C0);
		}
	};

	class CWorld
	{
	public:
		CPed* LocalPlayer()
		{
			if (!this) return 0;
			return (CPed*)Framework::Memory::ReadMemory<uint64_t>(this + 0x8);
		}
	};
}
