#pragma once

#include <cstdint>

namespace Cheat
{
#pragma region BONES_MASK
// Defini��es dos ossos do esqueleto (IDs)
#define SKEL_ROOT 0x0                  // Raiz do esqueleto
#define SKEL_Pelvis 0x2e28             // P�lvis / Quadril
#define SKEL_L_Thigh 0xe39f            // Coxa Esquerda
#define SKEL_L_Calf 0xf9bb             // Panturrilha Esquerda
#define SKEL_L_Foot 0x3779             // P� Esquerdo
#define SKEL_L_Toe0 0x83c              // Dedo do P� Esquerdo
#define IK_L_Foot 0xfedd               // IK P� Esquerdo (Cinem�tica Inversa)
#define PH_L_Foot 0xe175               // F�sica P� Esquerdo
#define MH_L_Knee 0xb3fe               // Joelho Esquerdo
#define SKEL_R_Thigh 0xca72            // Coxa Direita
#define SKEL_R_Calf 0x9000             // Panturrilha Direita
#define SKEL_R_Foot 0xcc4d             // P� Direito
#define SKEL_R_Toe0 0x512d             // Dedo do P� Direito
#define IK_R_Foot 0x8aae               // IK P� Direito
#define PH_R_Foot 0x60e6               // F�sica P� Direito
#define MH_R_Knee 0x3fcf               // Joelho Direito
#define RB_L_ThighRoll 0x5c57          // Rota��o Coxa Esquerda
#define RB_R_ThighRoll 0x192a          // Rota��o Coxa Direita
#define SKEL_Spine_Root 0xe0fd         // Base da Coluna
#define SKEL_Spine0 0x5c01             // Coluna 0
#define SKEL_Spine1 0x60f0             // Coluna 1
#define SKEL_Spine2 0x60f1             // Coluna 2
#define SKEL_Spine3 0x60f2             // Coluna 3 (Peito superior)
#define SKEL_L_Clavicle 0xfcd9         // Clav�cula Esquerda
#define SKEL_L_UpperArm 0xb1c5         // Bra�o Superior Esquerdo
#define SKEL_L_Forearm 0xeeeb          // Antebra�o Esquerdo
#define SKEL_L_Hand 0x49d9             // M�o Esquerda
#define SKEL_L_Finger00 0x67f2         // Dedo E 00
#define SKEL_L_Finger01 0xff9          // Dedo E 01
#define SKEL_L_Finger02 0xffa          // Dedo E 02
#define SKEL_L_Finger10 0x67f3         // Dedo E 10
#define SKEL_L_Finger11 0x1049         // Dedo E 11
#define SKEL_L_Finger12 0x104a         // Dedo E 12
#define SKEL_L_Finger20 0x67f4         // Dedo E 20
#define SKEL_L_Finger21 0x1059         // Dedo E 21
#define SKEL_L_Finger22 0x105a         // Dedo E 22
#define SKEL_L_Finger30 0x67f5         // Dedo E 30
#define SKEL_L_Finger31 0x1029         // Dedo E 31
#define SKEL_L_Finger32 0x102a         // Dedo E 32
#define SKEL_L_Finger40 0x67f6         // Dedo E 40
#define SKEL_L_Finger41 0x1039         // Dedo E 41
#define SKEL_L_Finger42 0x103a         // Dedo E 42
#define PH_L_Hand 0xeb95               // F�sica M�o Esquerda
#define IK_L_Hand 0x8cbd               // IK M�o Esquerda
#define RB_L_ForeArmRoll 0xee4f        // Rota��o Antebra�o Esquerdo
#define RB_L_ArmRoll 0x1470            // Rota��o Bra�o Esquerdo
#define MH_L_Elbow 0x58b7              // Cotovelo Esquerdo
#define SKEL_R_Clavicle 0x29d2         // Clav�cula Direita
#define SKEL_R_UpperArm 0x9d4d         // Bra�o Superior Direito
#define SKEL_R_Forearm 0x6e5c          // Antebra�o Direito
#define SKEL_R_Hand 0xdead             // M�o Direita
#define SKEL_R_Finger00 0xe5f2         // Dedo D 00
#define SKEL_R_Finger01 0xfa10         // Dedo D 01
#define SKEL_R_Finger02 0xfa11         // Dedo D 02
#define SKEL_R_Finger10 0xe5f3         // Dedo D 10
#define SKEL_R_Finger11 0xfa60         // Dedo D 11
#define SKEL_R_Finger12 0xfa61         // Dedo D 12
#define SKEL_R_Finger20 0xe5f4         // Dedo D 20
#define SKEL_R_Finger21 0xfa70         // Dedo D 21
#define SKEL_R_Finger22 0xfa71         // Dedo D 22
#define SKEL_R_Finger30 0xe5f5         // Dedo D 30
#define SKEL_R_Finger31 0xfa40         // Dedo D 31
#define SKEL_R_Finger32 0xfa41         // Dedo D 32
#define SKEL_R_Finger40 0xe5f6         // Dedo D 40
#define SKEL_R_Finger41 0xfa50         // Dedo D 41
#define SKEL_R_Finger42 0xfa51         // Dedo D 42
#define PH_R_Hand 0x6f06               // F�sica M�o Direita
#define IK_R_Hand 0x188e               // IK M�o Direita
#define RB_R_ForeArmRoll 0xab22        // Rota��o Antebra�o Direito
#define RB_R_ArmRoll 0x90ff            // Rota��o Bra�o Direito
#define MH_R_Elbow 0xbb0               // Cotovelo Direito
#define SKEL_Neck_1 0x9995             // Pesco�o
#define SKEL_Head 0x796e               // Cabe�a
#define IK_Head 0x322c                 // IK Cabe�a
#define FACIAL_facialRoot 0xfe2c       // Raiz Facial
#define FB_L_Brow_Out_000 0xe3db       // Sobrancelha Esquerda Externa
#define FB_L_Lid_Upper_000 0xb2b6      // P�lpebra Superior Esquerda
#define FB_L_Eye_000 0x62ac            // Olho Esquerdo
#define FB_L_CheekBone_000 0x542e      // Ma�� do Rosto Esquerda
#define FB_L_Lip_Corner_000 0x74ac     // Canto da Boca Esquerdo
#define FB_R_Lid_Upper_000 0xaa10      // P�lpebra Superior Direita
#define FB_R_Eye_000 0x6b52            // Olho Direito
#define FB_R_CheekBone_000 0x4b88      // Ma�� do Rosto Direita
#define FB_R_Brow_Out_000 0x54c        // Sobrancelha Direita Externa
#define FB_R_Lip_Corner_000 0x2ba6     // Canto da Boca Direito
#define FB_Brow_Centre_000 0x9149      // Centro da Sobrancelha
#define FB_UpperLipRoot_000 0x4ed2     // Raiz do L�bio Superior
#define FB_UpperLip_000 0xf18f         // L�bio Superior
#define FB_L_Lip_Top_000 0x4f37        // Topo do L�bio Esquerdo
#define FB_R_Lip_Top_000 0x4537        // Topo do L�bio Direito
#define FB_Jaw_000 0xb4a0              // Mand�bula
#define FB_LowerLipRoot_000 0x4324     // Raiz do L�bio Inferior
#define FB_LowerLip_000 0x508f         // L�bio Inferior
#define FB_L_Lip_Bot_000 0xb93b        // Base do L�bio Esquerdo
#define FB_R_Lip_Bot_000 0xc33b        // Base do L�bio Direito
#define FB_Tongue_000 0xb987           // L�ngua
#define RB_Neck_1 0x8b93               // Rota��o Pesco�o
#define IK_Root 0xdd1c                 // IK Raiz
#pragma endregion



enum eCarLockState
{
	CARLOCK_NONE = 0,                       // Nenhuma tranca
	CARLOCK_UNLOCKED = 1,                   // Destrancado
	CARLOCK_LOCKED,                         // Trancado
	CARLOCK_LOCKOUT_PLAYER_ONLY,            // Trancado apenas p/ player
	CARLOCK_LOCKED_PLAYER_INSIDE,           // Trancado com player dentro
	CARLOCK_LOCKED_INITIALLY,               // Trancado inicialmente
	CARLOCK_FORCE_SHUT_DOORS,               // For�ar portas fechadas
	CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED,      // Trancado mas sofre dano
	CARLOCK_LOCKED_BUT_BOOT_UNLOCKED,       // Trancado, porta-malas aberto
	CARLOCK_LOCKED_NO_PASSENGERS,           // Trancado sem passageiros
	CARLOCK_CANNOT_ENTER,                   // N�o pode entrar
	CARLOCK_PARTIALLY,                      // Parcialmente
	CARLOCK_LOCKED_EXCEPT_TEAM1,            // Trancado exceto time 1
	CARLOCK_LOCKED_EXCEPT_TEAM2,            // Trancado exceto time 2
	CARLOCK_LOCKED_EXCEPT_TEAM3,            // Trancado exceto time 3
	CARLOCK_LOCKED_EXCEPT_TEAM4,            // Trancado exceto time 4
	CARLOCK_LOCKED_EXCEPT_TEAM5,            // Trancado exceto time 5
	CARLOCK_LOCKED_EXCEPT_TEAM6,            // Trancado exceto time 6
	CARLOCK_LOCKED_EXCEPT_TEAM7,            // Trancado exceto time 7
	CARLOCK_LOCKED_EXCEPT_TEAM8,            // Trancado exceto time 8
	CARLOCK_NUM_STATES,                     // Numero de estados
};

enum class eDamageType : int32_t
{
	Unknown,            // Desconhecido
	None,               // Nenhum
	Melee,              // Corpo a corpo
	Bullet,             // Bala
	BulletRubber,       // Bala de borracha
	Explosive,          // Explosivo
	Fire,               // Fogo
	Collision,          // Colis�o
	Fall,               // Queda
	Drown,              // Afogamento
	Electric,           // El�trico
	BarbedWire,         // Arame farpado
	FireExtinguisher,   // Extintor
	Smoke,              // Fuma�a
	WaterCannon,        // Canh�o de �gua
	Tranquilizer        // Tranquilizante
};

enum BlipColor
{
	ColorWhite = 0,             // Branco
	ColorRed = 1,               // Vermelho
	ColorGreen = 2,             // Verde
	ColorBlue = 3,              // Azul
	ColorPlayer = 4,            // Cor do Player
	ColorYellow = 5,            // Amarelo
	ColorPurple = 7,            // Roxo
	ColorVehicle = 38,          // Ve�culo
	ColorMichael = 42,          // Michael (Azul)
	ColorFranklin = 43,         // Franklin (Verde)
	ColorTrevor = 44,           // Trevor (Laranja)
	ColorMissionRed = 49,       // Vermelho Miss�o
	ColorMissionVehicle = 54,   // Ve�culo Miss�o
	ColorYellowMission = 66,    // Amarelo Miss�o
	ColorYellowMission2 = 60,   // Amarelo Miss�o 2
	ColorWaypoint = 84          // Marcador de Rota (Roxo)
};

enum BlipSprite
{
	SpriteStandard = 1,                 // Padr�o
	SpriteBig = 2,                      // Grande
	SpritePoliceOfficer = 3,            // Policial
	SpritePoliceArea = 4,               // �rea Policial
	SpriteSquare = 5,                   // Quadrado
	SpritePlayer = 6,                   // Jogador
	SpriteNorth = 7,                    // Norte
	SpriteWaypoint = 8,                 // Marcador
	SpriteBigCircle = 9,                // C�rculo Grande
	SpriteBigCircleOutline = 10,        // Borda C�rculo Grande
	SpriteArrowUpOutlined = 11,         // Seta Cima Borda
	SpriteArrowDownOutlined = 12,       // Seta Baixo Borda
	SpriteArrowUp = 13,                 // Seta Cima
	SpriteArrowDown = 14,               // Seta Baixo
	SpritePoliceHelicopterAnimated = 15,// Heli Policia Animado
	SpriteJet = 16,                     // Jato
	SpriteNumber1 = 17,
	SpriteNumber2 = 18,
	SpriteNumber3 = 19,
	SpriteNumber4 = 20,
	SpriteNumber5 = 21,
	SpriteNumber6 = 22,
	SpriteNumber7 = 23,
	SpriteNumber8 = 24,
	SpriteNumber9 = 25,
	SpriteNumber10 = 26,
	SpriteGTAOCrew = 27,                // Crew GTAO
};

enum BlipSprite2
{
	SpriteGTAOFriendly = 28,            // Amigo GTAO
	SpriteLift = 36,                    // Elevador
	SpriteRaceFinish = 38,              // Chegada Corrida
	SpriteSafehouse = 40,               // Casa Segura
	SpritePoliceOfficer2 = 41,          // Policial 2
	SpritePoliceCarDot = 42,            // Carro Policia Ponto
	SpritePoliceHelicopter = 43,        // Heli Policia
	SpriteChatBubble = 47,              // Bal�o Chat
	SpriteGarage2 = 50,                 // Garagem 2
	SpriteDrugs = 51,                   // Drogas
	SpriteStore = 52,                   // Loja
	SpritePoliceCar = 56,               // Carro Policia
	SpritePolicePlayer = 58,            // Player Policia
	SpritePoliceStation = 60,           // Delegacia
	SpriteHospital = 61,                // Hospital
	SpriteHelicopter = 64,              // Helic�ptero
	SpriteStrangersAndFreaks = 65,      // Estranhos e Doidos
	SpriteArmoredTruck = 66,            // Carro Forte
	SpriteTowTruck = 68,                // Guincho
	SpriteBarber = 71,                  // Barbeiro
	SpriteLosSantosCustoms = 72,        // LS Customs
	SpriteClothes = 73,                 // Roupas
	SpriteTattooParlor = 75,            // Tatuagem
	SpriteSimeon = 76,                  // Simeon
	SpriteLester = 77,                  // Lester
	SpriteMichael = 78,                 // Michael
	SpriteTrevor = 79,                  // Trevor
	SpriteRampage = 84,                 // Chacina
	SpriteVinewoodTours = 85,           // Tour Vinewood
	SpriteLamar = 86,                   // Lamar
	SpriteFranklin = 88,                // Franklin
	SpriteChinese = 89,                 // Chin�s
	SpriteAirport = 90,                 // Aeroporto
	SpriteBar = 93,                     // Bar
	SpriteBaseJump = 94,                // Base Jump
	SpriteCarWash = 100,                // Lava Jato
	SpriteComedyClub = 102,             // Clube Com�dia
	SpriteDart = 103,                   // Dardos
	SpriteFIB = 106,                    // FIB
	SpriteDollarSign = 108,             // Cifr�o
	SpriteGolf = 109,                   // Golfe
	SpriteAmmuNation = 110,             // AmmuNation
	SpriteExile = 112,                  // Ex�lio
	SpriteShootingRange = 119,          // Estande Tiro
	SpriteSolomon = 120,                // Solomon
	SpriteStripClub = 121,              // Strip Club
	SpriteTennis = 122,                 // Tenis
	SpriteTriathlon = 126,              // Triatlo
	SpriteOffRoadRaceFinish = 127,      // Chegada Offroad
	SpriteKey = 134,                    // Chave
	SpriteMovieTheater = 135,           // Cinema
	SpriteMusic = 136,                  // M�sica
	SpriteMarijuana = 140,              // Maconha
	SpriteHunting = 141,                // Ca�a
	SpriteArmsTraffickingGround = 147,  // Tr�fico Armas Terra
	SpriteNigel = 149,                  // Nigel
	SpriteAssaultRifle = 150,           // Rifle Assalto
	SpriteBat = 151,                    // Taco
	SpriteGrenade = 152,                // Granada
	SpriteHealth = 153,                 // Vida
	SpriteKnife = 154,                  // Faca
	SpriteMolotov = 155,                // Molotov
	SpritePistol = 156,                 // Pistola
	SpriteRPG = 157,                    // RPG
	SpriteShotgun = 158,                // Escopeta
	SpriteSMG = 159,                    // Submetralhadora
	SpriteSniper = 160,                 // Sniper
	SpriteSonicWave = 161,              // Onda S�nica
	SpritePointOfInterest = 162,        // Ponto Interesse
	SpriteGTAOPassive = 163,            // Passivo GTAO
	SpriteGTAOUsingMenu = 164,          // Usando Menu GTAO
	SpriteLink = 171,                   // Link
	SpriteMinigun = 173,                // Minigun
	SpriteGrenadeLauncher = 174,        // Lan�a-Granada
	SpriteArmor = 175,                  // Colete
	SpriteCastle = 176,                 // Castelo
	SpriteCamera = 184,                 // C�mera
	SpriteHandcuffs = 188,              // Algemas
	SpriteYoga = 197,                   // Yoga
	SpriteCab = 198,                    // Taxi
	SpriteNumber11 = 199,
	SpriteNumber12 = 200,
	SpriteNumber13 = 201,
	SpriteNumber14 = 202,
	SpriteNumber15 = 203,
	SpriteNumber16 = 204,
	SpriteShrink = 205,                 // Psic�logo
	SpriteEpsilon = 206,                // Epsilon
	SpritePersonalVehicleCar = 225,     // Ve�culo Pessoal Carro
	SpritePersonalVehicleBike = 226,    // Ve�culo Pessoal Moto
	SpriteCustody = 237,                // Cust�dia
	SpriteArmsTraffickingAir = 251,     // Tr�fico Armas Ar
	SpriteFairground = 266,             // Parque Divers�es
	SpritePropertyManagement = 267,     // Ger�ncia Propriedade
	SpriteAltruist = 269,               // Altru�stas
	SpriteEnemy = 270,                  // Inimigo
	SpriteChop = 273,                   // Chop
	SpriteDead = 274,                   // Morto
	SpriteHooker = 279,                 // Prostituta
	SpriteFriend = 280,                 // Amigo
	SpriteBountyHit = 303,              // Recompensa
	SpriteGTAOMission = 304,            // Miss�o GTAO
	SpriteGTAOSurvival = 305,           // Sobreviv�ncia GTAO
	SpriteCrateDrop = 306,              // Caixa Drop
	SpritePlaneDrop = 307,              // Avi�o Drop
	SpriteSub = 308,                    // Submarino
	SpriteRace = 309,                   // Corrida
	SpriteDeathmatch = 310,             // Mata-Mata
	SpriteArmWrestling = 311,           // Queda de Bra�o
	SpriteAmmuNationShootingRange = 313,// Estande AmmuNation
	SpriteRaceAir = 314,                // Corrida A�rea
	SpriteRaceCar = 315,                // Corrida Carro
	SpriteRaceSea = 316,                // Corrida Mar
	SpriteGarbageTruck = 318,           // Caminh�o Lixo
	SpriteMotorCycle = 348,             // Motocicleta
	SpriteSafehouseForSale = 350,       // Casa a Venda
	SpritePackage = 351,                // Pacote
	SpriteMartinMadrazo = 352,          // Martin Madrazo
	SpriteEnemyHelicopter = 353,        // Heli Inimigo
	SpriteBoost = 354,                  // Boost
	SpriteDevin = 355,                  // Devin
	SpriteMarina = 356,                 // Marina
	SpriteGarage = 357,                 // Garagem
	SpriteGolfFlag = 358,               // Bandeira Golfe
	SpriteHangar = 359,                 // Hangar
	SpriteHelipad = 360,                // Heliponto
	SpriteJerryCan = 361,               // Gal�o Gasolina
	SpriteMasks = 362,                  // M�scaras
	SpriteHeistSetup = 363,             // Prepara��o Golpe
	SpriteIncapacitated = 364,          // Incapacitado
	SpritePickupSpawn = 365,            // Spawn Pickup
	SpriteBoilerSuit = 366,             // Macac�o
	SpriteCompleted = 367,              // Completado
	SpriteRockets = 368,                // Foguetes
	SpriteGarageForSale = 369,          // Garagem Venda
	SpriteHelipadForSale = 370,         // Heliponto Venda
	SpriteMarinaForSale = 371,          // Marina Venda
	SpriteHangarForSale = 372,          // Hangar Venda
	SpriteBusiness = 374,               // Neg�cio
	SpriteBusinessForSale = 375,        // Neg�cio Venda
	SpriteRaceBike = 376,               // Corrida Moto
	SpriteParachute = 377,              // Paraquedas
	SpriteTeamDeathmatch = 378,         // Mata-Mata Equipe
	SpriteRaceFoot = 379,               // Corrida a p�
	SpriteVehicleDeathmatch = 380,      // Mata-Mata Ve�culo
	SpriteBarry = 381,                  // Barry
	SpriteDom = 382,                    // Dom
	SpriteMaryAnn = 383,                // MaryAnn
	SpriteCletus = 384,                 // Cletus
	SpriteJosh = 385,                   // Josh
	SpriteMinute = 386,                 // Minuto
	SpriteOmega = 387,                  // Omega
	SpriteTonya = 388,                  // Tonya
	SpritePaparazzo = 389,              // Paparazzi
	SpriteCrosshair = 390,              // Mira
	SpriteCreator = 398,                // Criador
	SpriteCreatorDirection = 399,       // Dire��o Criador
	SpriteAbigail = 400,                // Abigail
	SpriteBlimp = 401,                  // Dirig�vel
	SpriteRepair = 402,                 // Reparo
	SpriteTestosterone = 403,           // Testosterona
	SpriteDinghy = 404,                 // Bote
	SpriteFanatic = 405,                // Fan�tico
	SpriteInformation = 407,            // Informa��o
	SpriteCaptureBriefcase = 408,       // Maleta Captura
	SpriteLastTeamStanding = 409,       // LTS
	SpriteBoat = 410,                   // Barco
	SpriteCaptureHouse = 411,           // Casa Captura
	SpriteJerryCan2 = 415,              // Gal�o 2
	SpriteRP = 416,                     // RP
	SpriteGTAOPlayerSafehouse = 417,    // Casa Player GTAO
	SpriteGTAOPlayerSafehouseDead = 418,// Casa Player GTAO Morto
	SpriteCaptureAmericanFlag = 419,    // Bandeira EUA Captura
	SpriteCaptureFlag = 420,            // Bandeira Captura
	SpriteTank = 421,                   // Tanque
	SpriteHelicopterAnimated = 422,     // Heli Animado
	SpritePlane = 423,                  // Avi�o
	SpriteJet2 = 424,                   // Jato 2
	SpritePlayerNoColor = 425,          // Player Sem Cor
	SpriteGunCar = 426,                 // Carro Armado
	SpriteSpeedboat = 427,              // Lancha
	SpriteHeist = 428,                  // Golpe
	SpriteStopwatch = 430,              // Cron�metro
	SpriteDollarSignCircled = 431,      // Cifr�o Circulado
	SpriteCrosshair2 = 432,             // Mira 2
	SpriteDollarSignSquared = 434,      // Cifr�o Quadrado
};

enum eExplosionTag : int32_t
{
	DONTCARE = -1,                      // N�o importa
	GRENADE,                            // Granada
	GRENADELAUNCHER,                    // Lan�a-Granada
	STICKYBOMB,                         // Bomba Adesiva
	MOLOTOV,                            // Molotov
	ROCKET,                             // Foguete
	TANKSHELL,                          // Bala Tanque
	HI_OCTANE,                          // Alta Octanagem
	CAR,                                // Carro
	PLANE,                              // Avi�o
	PETROL_PUMP,                        // Bomba Gasolina
	BIKE,                               // Moto
	DIR_STEAM,                          // Vapor Direcional
	DIR_FLAME,                          // Chama Direcional
	DIR_WATER_HYDRANT,                  // Hidrante
	DIR_GAS_CANISTER,                   // Gal�o G�s
	BOAT,                               // Barco
	SHIP_DESTROY,                       // Destrui��o Navio
	TRUCK,                              // Caminh�o
	BULLET,                             // Bala Explosiva
	SMOKEGRENADELAUNCHER,               // Lan�a Granada Fuma�a
	SMOKEGRENADE,                       // Granada Fuma�a
	BZGAS,                              // G�s BZ
	FLARE,                              // Sinalizador
	GAS_CANISTER,                       // Lata G�s
	EXTINGUISHER,                       // Extintor
	_0x988620B8,
	EXP_TAG_TRAIN,                      // Trem
	EXP_TAG_BARREL,                     // Barril
	EXP_TAG_PROPANE,                    // Propano
	EXP_TAG_BLIMP,                      // Dirig�vel
	EXP_TAG_DIR_FLAME_EXPLODE,          // Chama Explode
	EXP_TAG_TANKER,                     // Tanqueiro
	PLANE_ROCKET,                       // Foguete Avi�o
	EXP_TAG_VEHICLE_BULLET,             // Bala Ve�culo
	EXP_TAG_GAS_TANK,                   // Tanque G�s
	EXP_TAG_BIRD_CRAP,                  // Caca P�ssaro
	EXP_TAG_RAILGUN,                    // Railgun
	EXP_TAG_BLIMP2,                     // Dirig�vel 2
	EXP_TAG_FIREWORK,                   // Fogos
	EXP_TAG_SNOWBALL,                   // Bola Neve
	EXP_TAG_PROXMINE,                   // Mina Proximidade
	EXP_TAG_VALKYRIE_CANNON,            // Canh�o Valkyrie
	EXP_TAG_AIR_DEFENCE,                // Defesa A�rea
	EXP_TAG_PIPEBOMB,                   // Bomba Tubo
	EXP_TAG_VEHICLEMINE,                // Mina Ve�culo
	EXP_TAG_EXPLOSIVEAMMO,              // Muni��o Explosiva
	EXP_TAG_APCSHELL,                   // Bala APC
	EXP_TAG_BOMB_CLUSTER,               // Bomba Cluster
	EXP_TAG_BOMB_GAS,                   // Bomba G�s
	EXP_TAG_BOMB_INCENDIARY,            // Bomba Incendi�ria
	EXP_TAG_BOMB_STANDARD,              // Bomba Padr�o
	EXP_TAG_TORPEDO,                    // Torpedo
	EXP_TAG_TORPEDO_UNDERWATER,         // Torpedo Submerso
	EXP_TAG_BOMBUSHKA_CANNON,           // Canh�o Bombushka
	EXP_TAG_BOMB_CLUSTER_SECONDARY,     // Cluster Secund�ria
	EXP_TAG_HUNTER_BARRAGE,             // Barragem Hunter
	EXP_TAG_HUNTER_CANNON,              // Canh�o Hunter
	EXP_TAG_ROGUE_CANNON,               // Canh�o Rogue
	EXP_TAG_MINE_UNDERWATER,            // Mina Submersa
	EXP_TAG_ORBITAL_CANNON,             // Canh�o Orbital
	EXP_TAG_BOMB_STANDARD_WIDE,         // Bomba Larga
	EXP_TAG_EXPLOSIVEAMMO_SHOTGUN,      // Explosiva Shotgun
	EXP_TAG_OPPRESSOR2_CANNON,          // Canh�o Oppressor 2
	EXP_TAG_MORTAR_KINETIC,             // Morteiro Cin�tico
	EXP_TAG_VEHICLEMINE_KINETIC,        // Mina Veic Cin�tica
	EXP_TAG_VEHICLEMINE_EMP,            // Mina Veic EMP
	EXP_TAG_VEHICLEMINE_SPIKE,          // Mina Veic Espinho
	EXP_TAG_VEHICLEMINE_SLICK,          // Mina Veic �leo
	EXP_TAG_VEHICLEMINE_TAR,            // Mina Veic Piche
	EXP_TAG_SCRIPT_DRONE,               // Drone Script
	EXP_TAG_RAYGUN,                     // Raygun (Alien)
	EXP_TAG_BURIEDMINE,                 // Mina Enterrada
	EXP_TAG_SCRIPT_MISSILE,             // M�ssil Script
	EXP_TAG_RCTANK_ROCKET,              // Foguete Tank RC
	EXP_TAG_BOMB_WATER,                 // Bomba �gua
	EXP_TAG_BOMB_WATER_SECONDARY,       // Bomba �gua Sec.
	_0xF728C4A9,
	_0xBAEC056F,
	EXP_TAG_FLASHGRENADE,               // Granada Flash
	EXP_TAG_STUNGRENADE,                // Granada Atordoante
	_0x763D3B3B,
	EXP_TAG_SCRIPT_MISSILE_LARGE,       // M�ssil Grande
	EXP_TAG_SUBMARINE_BIG,              // Submarino Grande
	EXP_TAG_EMPLAUNCHER_EMP,            // Lan�ador EMP
};

enum class CVehicleModelInfoFlags : std::uint16_t
{
	SMALL_WORKER,                       // Trabalhador Pequeno
	BIG,                                // Grande
	NO_BOOT,                            // Sem Porta-Malas
	ONLY_DURING_OFFICE_HOURS,           // Apenas Hor�rio Comercial
	BOOT_IN_FRONT,                      // Porta-Malas na Frente
	IS_VAN,                             // � Van
	AVOID_TURNS,                        // Evita Curvas
	HAS_LIVERY,                         // Tem Livery (Pintura)
	LIVERY_MATCH_EXTRA,                 // Livery Combina Extra
	SPORTS,                             // Esportivo
	DELIVERY,                           // Entrega
	UNK_0xB5A93F62,
	ONLY_ON_HIGHWAYS,                   // Apenas Rodovias
	TALL_SHIP,                          // Navio Alto
	SPAWN_ON_TRAILER,                   // Spawn em Trailer
	SPAWN_BOAT_ON_TRAILER,              // Spawn Barco em Trailer
	EXTRAS_GANG,                        // Extras Gangue
	EXTRAS_CONVERTIBLE,                 // Extras Convers�vel
	EXTRAS_TAXI,                        // Extras Taxi
	EXTRAS_RARE,                        // Extras Raro
	EXTRAS_REQUIRE,                     // Extras Requer
	EXTRAS_STRONG,                      // Extras Forte
	EXTRAS_ONLY_BREAK_WHEN_DESTROYED,   // Extras Quebra S� Destru�do
	EXTRAS_SCRIPT,                      // Extras Script
	EXTRAS_ALL,                         // Extras Todos
	EXTRAS_MATCH_LIVERY,                // Extras Combina Livery
	DONT_ROTATE_TAIL_ROTOR,             // N�o Rodar Rotor Traseiro
	PARKING_SENSORS,                    // Sensor Estacionamento
	PEDS_CAN_STAND_ON_TOP,              // Peds Podem Ficar Em Cima
	UNK_0x77C9F804,
	GEN_NAVMESH,                        // Gerar Navmesh
	LAW_ENFORCEMENT,                    // Pol�cia
	EMERGENCY_SERVICE,                  // Servi�o Emerg�ncia
	DRIVER_NO_DRIVE_BY,                 // Motorista Sem Driveby
	NO_RESPRAY,                         // Sem Pintura
	IGNORE_ON_SIDE_CHECK,               // Ignorar Checagem Lado
	RICH_CAR,                           // Carro Rico
	AVERAGE_CAR,                        // Carro M�dio
	POOR_CAR,                           // Carro Pobre
	ALLOWS_RAPPEL,                      // Permite Rapel
	DONT_CLOSE_DOOR_UPON_EXIT,          // N�o Fechar Porta ao Sair
	USE_HIGHER_DOOR_TORQUE,             // Mais Torque na Porta
	DISABLE_THROUGH_WINDSHIELD,         // Desativar Pelo Para-brisa
	IS_ELECTRIC,                        // � El�trico
	NO_BROKEN_DOWN_SCENARIO,            // Sem Cen�rio Quebrado
	IS_JETSKI,                          // � Jetski
	DAMPEN_STICKYBOMB_DAMAGE,           // Reduzir Dano Sticky
	DONT_SPAWN_IN_CARGEN,               // N�o Spawnar CarGen
	IS_OFFROAD_VEHICLE,                 // � Offroad
	INCREASE_PED_COMMENTS,              // Mais Coment�rios Peds
	EXPLODE_ON_CONTACT,                 // Explode ao Contato
	USE_FAT_INTERIOR_LIGHT,             // Luz Interior Forte
	HEADLIGHTS_USE_ACTUAL_BONE_POS,     // Far�is Usam Osso Real
	FAKE_EXTRALIGHTS,                   // Luzes Extras Falsas
	CANNOT_BE_MODDED,                   // N�o Modific�vel
	DONT_SPAWN_AS_AMBIENT,              // N�o Spawnar Ambiente
	IS_BULKY,                           // Volumoso
	BLOCK_FROM_ATTRACTOR_SCENARIO,      // Bloquear Atrator
	IS_BUS,                             // � �nibus
	USE_STEERING_PARAM_FOR_LEAN,        // Dire��o Para Inclina��o
	CANNOT_BE_DRIVEN_BY_PLAYER,         // N�o Dirig�vel Pelo Player
	SPRAY_PETROL_BEFORE_EXPLOSION,      // Espalha Gasolina Antes Explos�o
	ATTACH_TRAILER_ON_HIGHWAY,          // Anexar Trailer Rodovia
	ATTACH_TRAILER_IN_CITY,             // Anexar Trailer Cidade
	HAS_NO_ROOF,                        // Sem Teto
	ALLOW_TARGETING_OF_OCCUPANTS,       // Permite Mirar Ocupantes
	RECESSED_HEADLIGHT_CORONAS,         // Coronas Farol Recuadas
	RECESSED_TAILLIGHT_CORONAS,         // Coronas Lanterna Recuadas
	IS_TRACKED_FOR_TRAILS,              // Rastreado Trilhas
	HEADLIGHTS_ON_LANDINGGEAR,          // Far�is no Trem Pouso
	CONSIDERED_FOR_VEHICLE_ENTRY_WHEN_STOOD_ON, // Entrar Quando Em Cima
	GIVE_SCUBA_GEAR_ON_EXIT,            // Dar Scuba Ao Sair
	IS_DIGGER,                          // Escavadeira
	IS_TANK,                            // Tanque
	USE_COVERBOUND_INFO_FOR_COVERGEN,   // CoverBound Info
	CAN_BE_DRIVEN_ON,                   // Pode Dirigir Em Cima
	HAS_BULLETPROOF_GLASS,              // Vidro � Prova Balas
	CANNOT_TAKE_COVER_WHEN_STOOD_ON,    // Sem Cover Em Cima
	INTERIOR_BLOCKED_BY_BOOT,           // Interior Bloq Porta-Malas
	DONT_TIMESLICE_WHEELS,              // N�o Timeslice Rodas
	FLEE_FROM_COMBAT,                   // Fugir Combate
	DRIVER_SHOULD_BE_FEMALE,            // Motorista Mulher
	DRIVER_SHOULD_BE_MALE,              // Motorista Homem
	COUNT_AS_FACEBOOK_DRIVEN,           // Conta Como FB Driven
	BIKE_CLAMP_PICKUP_LEAN_RATE,        // Clamp Inclina��o Moto
	PLANE_WEAR_ALTERNATIVE_HELMET,      // Capacete Alternativo Avi�o
	USE_STRICTER_EXIT_COLLISION_TESTS,  // Teste Colis�o Sa�da Estrito
	TWO_DOORS_ONE_SEAT,                 // Duas Portas Um Assento
	USE_LIGHTING_INTERIOR_OVERRIDE,     // Override Luz Interior
	USE_RESTRICTED_DRIVEBY_HEIGHT,      // Altura Restrita Driveby
	CAN_HONK_WHEN_FLEEING,              // Buzinar Fugindo
	PEDS_INSIDE_CAN_BE_SET_ON_FIRE_MP,  // Peds Dentro Fogo MP
	REPORT_CRIME_IF_STANDING_ON,        // Reportar Crime Em Cima
	HELI_USES_FIXUPS_ON_OPEN_DOOR,      // Heli Fixup Porta
	FORCE_ENABLE_CHASSIS_COLLISION,     // For�ar Colis�o Chassi
	CANNOT_BE_PICKUP_BY_CARGOBOB,       // N�o Pego Por Cargobob
	CAN_HAVE_NEONS,                     // Pode Ter Neon
	HAS_INTERIOR_EXTRAS,                // Tem Extras Interior
	HAS_TURRET_SEAT_ON_VEHICLE,         // Assento Torreta
	ALLOW_OBJECT_LOW_LOD_COLLISION,     // Colis�o Objeto Low LOD
	DISABLE_AUTO_VAULT_ON_VEHICLE,      // Desativar Pulo Auto
	USE_TURRET_RELATIVE_AIM_CALCULATION,// Calculo Mira Torreta Relativa
	USE_FULL_ANIMS_FOR_MP_WARP_ENTRY_POINTS, // Anims Completas Warp MP
	HAS_DIRECTIONAL_SHUFFLES,           // Shuffles Direcionais
	DISABLE_WEAPON_WHEEL_IN_FIRST_PERSON, // Sem Roda Armas 1� Pessoa
	USE_PILOT_HELMET,                   // Capacete Piloto
	USE_WEAPON_WHEEL_WITHOUT_HELMET,    // Roda Armas Sem Capacete
	PREFER_ENTER_TURRET_AFTER_DRIVER,   // Preferir Torreta Ap�s Motorista
	USE_SMALLER_OPEN_DOOR_RATIO_TOLERANCE, // Toler�ncia Porta Menor
	USE_HEADING_ONLY_IN_TURRET_MATRIX,  // Heading Apenas Matriz Torreta
	DONT_STOP_WHEN_GOING_TO_CLIMB_UP_POINT, // N�o Parar Subida
	HAS_REAR_MOUNTED_TURRET,            // Torreta Traseira
	DISABLE_BUSTING,                    // Desativar Pris�o (Busted)
	IGNORE_RWINDOW_COLLISION,           // Ignorar Colis�o Janela Dir
	HAS_GULL_WING_DOORS,                // Portas Asa Gaivota
	CARGOBOB_HOOK_UP_CHASSIS,           // Gancho Cargobob Chassi
	USE_FIVE_ANIM_THROW_FP,             // Anim Jogar FP
	ALLOW_HATS_NO_ROOF,                 // Chap�us Sem Teto
	HAS_REAR_SEAT_ACTIVITIES,           // Atividades Banco Tr�s
	HAS_LOWRIDER_HYDRAULICS,            // Hidr�ulica Lowrider
	HAS_BULLET_RESISTANT_GLASS,         // Vidro Resistente Bala
	HAS_INCREASED_RAMMING_FORCE,        // For�a Ramming Aumentada
	HAS_CAPPED_EXPLOSION_DAMAGE,        // Dano Explos�o Limitado
	HAS_LOWRIDER_DONK_HYDRAULICS,       // Hidr�ulica Donk
	HELICOPTER_WITH_LANDING_GEAR,       // Heli Trem Pouso
	JUMPING_CAR,                        // Carro Pulante
	HAS_ROCKET_BOOST,                   // Nitro Foguete
	RAMMING_SCOOP,                      // P� de Ar�ete
	HAS_PARACHUTE,                      // Paraquedas
	RAMP,                               // Rampa
	HAS_EXTRA_SHUFFLE_SEAT_ON_VEHICLE,  // Assento Shuffle Extra
	FRONT_BOOT,                         // Porta-Malas Frente
	HALF_TRACK,                         // Meia-Lagarta
	RESET_TURRET_SEAT_HEADING,          // Resetar Mira Torreta
	TURRET_MODS_ON_ROOF,                // Mods Torreta Teto
	UPDATE_WEAPON_BATTERY_BONES,        // Atualizar Ossos Bateria
	DONT_HOLD_LOW_GEARS_WHEN_ENGINE_UNDER_LOAD, // N�o Segurar Marcha Baixa
	HAS_GLIDER,                         // Planador
	INCREASE_LOW_SPEED_TORQUE,          // Mais Torque Baixa Vel.
	USE_AIRCRAFT_STYLE_WEAPON_TARGETING,// Mira Estilo Avi�o
	KEEP_ALL_TURRETS_SYNCHRONISED,      // Sincronizar Torretas
	SET_WANTED_FOR_ATTACHED_VEH,        // Procurado Veic Anexado
	TURRET_ENTRY_ATTACH_TO_DRIVER_SEAT, // Entrada Torreta Anexa Motorista
	USE_STANDARD_FLIGHT_HELMET,         // Capacete Voo Padr�o
	SECOND_TURRET_MOD,                  // Segunda Torreta
	THIRD_TURRET_MOD,                   // Terceira Torreta
	HAS_EJECTOR_SEATS,                  // Assentos Ejetores
	UNK_0x2028D687,
	HAS_JATO_BOOST_MOD,                 // Boost JATO
	IGNORE_TRAPPED_HULL_CHECK,          // Ignorar Hull Preso
	HOLD_TO_SHUFFLE,                    // Segurar P/ Trocar Lugar
	TURRET_MOD_WITH_NO_STOCK_TURRET,    // Mod Torreta Sem Stock
	EQUIP_UNARMED_ON_ENTER,             // Desarmar ao Entrar
	DISABLE_CAMERA_PUSH_BEYOND,         // Desativar Empurro Camera
	HAS_VERTICAL_FLIGHT_MODE,           // Voo Vertical
	HAS_OUTRIGGER_LEGS,                 // Pernas Estabilizadoras
	CAN_NAVIGATE_TO_ON_VEHICLE_ENTRY,   // Navegar Entrada
	DROP_SUSPENSION_WHEN_STOPPED,       // Baixar Suspens�o Parado
	DONT_CRASH_ABANDONED_NEAR_GROUND,   // N�o Crashar Abandonado Ch�o
	USE_INTERIOR_RED_LIGHT,             // Luz Vermelha Interior
	HAS_HELI_STRAFE_MODE,               // Heli Strafe
	HAS_VERTICAL_ROCKET_BOOST,          // Boost Vertical
	CREATE_WEAPON_MANAGER_ON_SPAWN,     // Criar Gerente Armas Spawn
	USE_ROOT_AS_BASE_LOCKON_POS,        // Raiz Base Lockon
	HEADLIGHTS_ON_TAP_ONLY,             // Far�is Toque
	CHECK_WARP_TASK_DURING_ENTER,       // Checar Warp Task
	USE_RESTRICTED_DRIVEBY_HEIGHT_HIGH, // Altura Driveby Alta
	INCREASE_CAMBER_WITH_SUSPENSION_MOD,// Aumentar Cambagem Susp.
	NO_HEAVY_BRAKE_ANIMATION,           // Sem Anim Freio Forte
	HAS_TWO_BONNET_BONES,               // Dois Ossos Cap�
	DONT_LINK_BOOT2,                    // N�o Linkar Boot2
	HAS_INCREASED_RAMMING_FORCE_WITH_CHASSIS_MOD, // Ramming Aumentado Chassi
	UNK_0x4C8630D9,
	HAS_EXTENDED_COLLISION_MODS,        // Colis�o Estendida
	HAS_NITROUS_MOD,                    // Nitro
	HAS_JUMP_MOD,                       // Pulo
	HAS_RAMMING_SCOOP_MOD,              // Ar�ete Mod
	HAS_SUPER_BRAKES_MOD,               // Super Freios
	CRUSHES_OTHER_VEHICLES,             // Esmaga Outros Ve�culos
	HAS_WEAPON_BLADE_MODS,              // L�minas
	HAS_WEAPON_SPIKE_MODS,              // Espinhos
	FORCE_BONNET_CAMERA_INSTEAD_OF_POV, // For�ar C�mera Cap�
	RAMP_MOD,                           // Rampa Mod
	HAS_TOMBSTONE,                      // L�pide (Arena War)
	HAS_SIDE_SHUNT,                     // Impulso Lateral
	HAS_FRONT_SPIKE_MOD,                // Espinho Frontal
	HAS_RAMMING_BAR_MOD,                // Barra Ar�ete
	TURRET_MODS_ON_CHASSIS5,            // Torreta Chassi 5
	HAS_SUPERCHARGER,                   // Supercharger
	IS_TANK_WITH_FLAME_DAMAGE,          // Tanque Dano Fogo
	DISABLE_DEFORMATION,                // Desativar Deforma��o
	ALLOW_RAPPEL_AI_ONLY,               // Rapel S� AI
	USE_RESTRICTED_DRIVEBY_HEIGHT_MID_ONLY, // Driveby M�dio
	FORCE_AUTO_VAULT_ON_VEHICLE_WHEN_STUCK, // Auto Pulo Preso
	SPOILER_MOD_DOESNT_INCREASE_GRIP,   // Aerof�lio Sem Grip
	NO_REVERSING_ANIMATION,             // Sem Anim R�
	IS_QUADBIKE_USING_BIKE_ANIMATIONS,  // Quadri Anim Moto
	IS_FORMULA_VEHICLE,                 // F�rmula 1
	LATCH_ALL_JOINTS,                   // Trancar Juntas
	REJECT_ENTRY_TO_VEHICLE_WHEN_STOOD_ON, // Rejeitar Entrada Em Cima
	CHECK_IF_DRIVER_SEAT_IS_CLOSER_THAN_TURRETS_WITH_ON_BOARD_ENTER, // Checar Motorista Perto
	RENDER_WHEELS_WITH_ZERO_COMPRESSION,// Render Rodas Sem Compress�o
	USE_LENGTH_OF_VEHICLE_BOUNDS_FOR_PLAYER_LOCKON_POS, // Bounds Lockon
	PREFER_FRONT_SEAT                   // Preferir Banco Frente
};

enum ePedConfigFlags
{
	CPED_CONFIG_FLAG_CreatedByFactory = 0,                     // Criado pelo sistema gerador do jogo (Factory)
	CPED_CONFIG_FLAG_CanBeShotInVehicle = 1,                   // Script pode impedir que o ped seja baleado ao dirigir um veículo (incluindo motos)
	CPED_CONFIG_FLAG_NoCriticalHits = 2,                       // O ped não pode ser morto por uma única bala (imune a headshots fatais)
	CPED_CONFIG_FLAG_DrownsInWater = 3,                        // O ped se afoga ou nada? (Controla se ele pode se afogar)
	CPED_CONFIG_FLAG_DrownsInSinkingVehicle = 4,               // O ped sofre dano enquanto está em um veículo afundando?
	CPED_CONFIG_FLAG_DiesInstantlyWhenSwimming = 5,            // O ped não sabe nadar e morrerá assim que precisar nadar
	CPED_CONFIG_FLAG_HasBulletProofVest = 6,                   // O ped está vestindo um colete à prova de balas
	CPED_CONFIG_FLAG_UpperBodyDamageAnimsOnly = 7,             // Força o ped a reproduzir apenas animações de dano na parte superior do corpo por armas
	CPED_CONFIG_FLAG_NeverFallOffSkis = 8,                     // O ped nunca cairá enquanto estiver em esquis
	CPED_CONFIG_FLAG_NeverEverTargetThisPed = 9,               // Controle de script sobre a mira do jogador
	CPED_CONFIG_FLAG_ThisPedIsATargetPriority = 10,            // Controle de script sobre a prioridade de mira do jogador
	CPED_CONFIG_FLAG_TargettableWithNoLos = 11,                // Pode ser mirado mesmo sem linha de visão (Line of Sight)
	CPED_CONFIG_FLAG_DoesntListenToPlayerGroupCommands = 12,   // O ped estará no grupo do jogador, mas não reagirá a comandos
	CPED_CONFIG_FLAG_NeverLeavesGroup = 13,                    // Nunca abandona o grupo
	CPED_CONFIG_FLAG_DoesntDropWeaponsWhenDead = 14,           // Comando de script para não soltar armas ao morrer
	CPED_CONFIG_FLAG_SetDelayedWeaponAsCurrent = 15,           // Quando a arma atrasada carregar, define-a como a atual
	CPED_CONFIG_FLAG_KeepTasksAfterCleanUp = 16,               // O ped continuará com a tarefa mesmo após a limpeza de peds do script
	CPED_CONFIG_FLAG_BlockNonTemporaryEvents = 17,             // Bloqueia quaisquer eventos que possam interromper as tarefas em execução
	CPED_CONFIG_FLAG_HasAScriptBrain = 18,                     // Possui um "Script Brain" (IA controlada por script)
	CPED_CONFIG_FLAG_WaitingForScriptBrainToLoad = 19,         // Aguardando o carregamento do Script Brain
	CPED_CONFIG_FLAG_AllowMedicsToReviveMe = 20,               // Nunca permite que médicos o revivam (Descrição oficial: "never allow")
	CPED_CONFIG_FLAG_MoneyHasBeenGivenByScript = 21,           // Script pode dar uma quantia específica de dinheiro (peds de script não dropam dinheiro por padrão)
	CPED_CONFIG_FLAG_NotAllowedToCrouch = 22,                  // O ped tem permissão para se agachar?
	CPED_CONFIG_FLAG_DeathPickupsPersist = 23,                 // Controle de script sobre que tipo de pickups são criados na morte
	CPED_CONFIG_FLAG_IgnoreSeenMelee = 24,                     // O ped não para para assistir lutas
	CPED_CONFIG_FLAG_ForceDieIfInjured = 25,                   // Missões peds morrem se forem feridos
	CPED_CONFIG_FLAG_DontDragMeOutCar = 26,                    // Força que este ped não possa ser retirado do carro (carjacked)
	CPED_CONFIG_FLAG_StayInCarOnJack = 27,                     // Mantém o ped no carro quando o jogador o rouba
	CPED_CONFIG_FLAG_ForceDieInCar = 28,                       // Não cai do carro se for morto
	CPED_CONFIG_FLAG_GetOutUndriveableVehicle = 29,            // Script pode impedir que peds saiam do veículo se estiver capotado ou indirigível
	CPED_CONFIG_FLAG_WillRemainOnBoatAfterMissionEnds = 30,    // Impede que peds saiam de barcos automaticamente após o fim da missão
	CPED_CONFIG_FLAG_DontStoreAsPersistent = 31,               // Alguns peds (como de missão) não devem ser armazenados como persistentes
	CPED_CONFIG_FLAG_WillFlyThroughWindscreen = 32,            // Vai voar pelo para-brisa em caso de batida forte
	CPED_CONFIG_FLAG_DieWhenRagdoll = 33,                      // Morre assim que entrar no estado de ragdoll (física simulada de queda)
	CPED_CONFIG_FLAG_HasHelmet = 34,                           // Atualmente possui capacete equipado?
	CPED_CONFIG_FLAG_UseHelmet = 35,                           // O ped tentará colocar o capacete?
	CPED_CONFIG_FLAG_DontTakeOffHelmet = 36,                   // O ped não tirará o capacete enquanto estiver definido
	CPED_CONFIG_FLAG_HideInCutscene = 37,                      // Fica invisível durante cutscenes
	CPED_CONFIG_FLAG_PedIsEnemyToPlayer = 38,                  // É inimigo do jogador (sempre hostil)
	CPED_CONFIG_FLAG_DisableEvasiveDives = 39,                 // Desativa os mergulhos evasivos/esquivas
	CPED_CONFIG_FLAG_PedGeneratesDeadBodyEvents = 40,          // Gera eventos chocantes como se estivesse morto
	CPED_CONFIG_FLAG_DontAttackPlayerWithoutWantedLevel = 41,  // Só ataca o jogador se o jogador tiver nível de procurado
	CPED_CONFIG_FLAG_DontInfluenceWantedLevel = 42,            // Qualquer crime contra este personagem é ignorado (sem reporte de crime)
	CPED_CONFIG_FLAG_DisablePlayerLockon = 43,                 // Desativa a trava de mira do jogador neste ped
	CPED_CONFIG_FLAG_DisableLockonToRandomPeds = 44,           // O ped não consegue travar a mira em pessoas aleatórias
	CPED_CONFIG_FLAG_AllowLockonToFriendlyPlayers = 45,        // Permite travar a mira em jogadores aliados
	CPED_CONFIG_FLAG_DisableHornAudioWhenDead = 46,            // Desativa a buzina quando um ped morre no carro e encosta a cabeça no volante
	CPED_CONFIG_FLAG_PedBeingDeleted = 47,                     // O ped está no processo de ser deletado da memória
	CPED_CONFIG_FLAG_BlockWeaponSwitching = 48,                // Desativa a troca de armas enquanto definido
	CPED_CONFIG_FLAG_BlockGroupPedAimedAtResponse = 49,        // Desativa o comportamento de peds do grupo de se agacharem quando mirados
	CPED_CONFIG_FLAG_WillFollowLeaderAnyMeans = 50,            // Define se peds do grupo usarão carros etc. para seguir o líder
	CPED_CONFIG_FLAG_BlippedByScript = 51,                     // Definido como verdadeiro se o personagem já foi marcado no radar (blip)
	CPED_CONFIG_FLAG_DrawRadarVisualField = 52,                // Desenha o campo visual deste ped no radar furtivo
	CPED_CONFIG_FLAG_StopWeaponFiringOnImpact = 53,            // Para o disparo da arma no impacto quando o ped a solta
	CPED_CONFIG_FLAG_DissableAutoFallOffTests = 54,            // Para o escaneamento de coisas para cair ao ser baleado pelo jogador
	CPED_CONFIG_FLAG_SteerAroundDeadBodies = 55,               // Força peds a desviarem de corpos mortos
	CPED_CONFIG_FLAG_ConstrainToNavMesh = 56,                  // O ped é restrito à superfície do navmesh
	CPED_CONFIG_FLAG_SyncingAnimatedProps = 57,                // Sincroniza animações de props anexados com os movimentos do ped
	CPED_CONFIG_FLAG_IsFiring = 58,                            // O ped está disparando
	CPED_CONFIG_FLAG_WasFiring = 59,                           // O ped estava disparando
	CPED_CONFIG_FLAG_IsStanding = 60,                          // Está de pé sobre algo
	CPED_CONFIG_FLAG_WasStanding = 61,                         // Estava de pé no frame anterior
	CPED_CONFIG_FLAG_InVehicle = 62,                           // Está em um veículo
	CPED_CONFIG_FLAG_OnMount = 63,                             // Está montado
	CPED_CONFIG_FLAG_AttachedToVehicle = 64,                   // Está anexado a um veículo
	CPED_CONFIG_FLAG_IsSwimming = 65,                          // Está nadando na água
	CPED_CONFIG_FLAG_WasSwimming = 66,                         // Estava nadando no frame anterior
	CPED_CONFIG_FLAG_IsSkiing = 67,                            // Está esquiando
	CPED_CONFIG_FLAG_IsSitting = 68,                           // Está sentado
	CPED_CONFIG_FLAG_KilledByStealth = 69,                     // Determina se este ped foi morto por uma ação furtiva (stealth)
	CPED_CONFIG_FLAG_KilledByTakedown = 70,                    // Determina se este ped foi morto por um nocaute (takedown)
	CPED_CONFIG_FLAG_Knockedout = 71,                          // Determina se este ped foi finalizado com um nocaute
	CPED_CONFIG_FLAG_ClearRadarBlipOnDeath = 72,               // Limpa ícones do radar automaticamente quando morrem
	CPED_CONFIG_FLAG_JustGotOffTrain = 73,                     // Usado pelo código de trem para pegar peds aleatórios
	CPED_CONFIG_FLAG_JustGotOnTrain = 74,                      // Usado pelo código de trem para pegar peds aleatórios
	CPED_CONFIG_FLAG_UsingCoverPoint = 75,                     // Definido quando um ped está em processo de usar um ponto de cobertura
	CPED_CONFIG_FLAG_IsInTheAir = 76,                          // Está no ar
	CPED_CONFIG_FLAG_KnockedUpIntoAir = 77,                    // Foi lançado ao ar por uma colisão de carro
	CPED_CONFIG_FLAG_IsAimingGun = 78,                         // Está mirando uma arma
	CPED_CONFIG_FLAG_HasJustLeftCar = 79,                      // Usado pela navegação para forçar escaneamento de colisões de carros
	CPED_CONFIG_FLAG_TargetWhenInjuredAllowed = 80,            // Permite ser alvo mesmo quando ferido
	CPED_CONFIG_FLAG_CurrLeftFootCollNM = 81,                  // Pegadas (pé esquerdo atual)
	CPED_CONFIG_FLAG_PrevLeftFootCollNM = 82,                  // Pegadas (pé esquerdo anterior)
	CPED_CONFIG_FLAG_CurrRightFootCollNM = 83,                 // Pegadas (pé direito atual)
	CPED_CONFIG_FLAG_PrevRightFootCollNM = 84,                 // Pegadas (pé direito anterior)
	CPED_CONFIG_FLAG_HasBeenBumpedInCar = 85,                  // O ped foi atingido por um carro enquanto dirigia
	CPED_CONFIG_FLAG_InWaterTaskQuitToClimbLadder = 86,        // A tarefa na água parou para atender pedido de subir escada
	CPED_CONFIG_FLAG_NMTwoHandedWeaponBothHandsConstrained = 87, // Ambas as mãos presas ao modelo da arma (usado em NM)
	CPED_CONFIG_FLAG_CreatedBloodPoolTimer = 88,               // Temporizador de criação de poça de sangue iniciado
	CPED_CONFIG_FLAG_DontActivateRagdollFromAnyPedImpact = 89, // Não ativa ragdoll por impacto de qualquer ped
	CPED_CONFIG_FLAG_GroupPedFailedToEnterCover = 90,          // Ped do grupo falhou em entrar em cobertura
	CPED_CONFIG_FLAG_AlreadyChattedOnPhone = 91,               // Já conversou no telefone
	CPED_CONFIG_FLAG_AlreadyReactedToPedOnRoof = 92,           // Já reagiu a um ped no telhado
	CPED_CONFIG_FLAG_ForcePedLoadCover = 93,                   // Força o ped a carregar cobertura (via script)
	CPED_CONFIG_FLAG_BlockCoweringInCover = 94,                // Bloqueia o ato de se encolher em cobertura
	CPED_CONFIG_FLAG_BlockPeekingInCover = 95,                 // Bloqueia o ato de espiar em cobertura
	CPED_CONFIG_FLAG_JustLeftCarNotCheckedForDoors = 96,       // Verificará obstruções na porta ao se mover pela primeira vez após sair do carro
	CPED_CONFIG_FLAG_VaultFromCover = 97,                      // Pular a partir da cobertura
	CPED_CONFIG_FLAG_AutoConversationLookAts = 98,             // Olha automaticamente para conversas
	CPED_CONFIG_FLAG_UsingCrouchedPedCapsule = 99,             // Indica que os limites do ped estão na configuração agachada
	CPED_CONFIG_FLAG_HasDeadPedBeenReported = 100,             // Indica se este ped morto já foi investigado
	CPED_CONFIG_FLAG_ForcedAim = 101,                          // Comportamento de mira sempre ativo (como se o gatilho estivesse pressionado)
	CPED_CONFIG_FLAG_SteersAroundPeds = 102,                   // Ativa/desativa o comportamento de desvio de baixo nível para peds e objetos
	CPED_CONFIG_FLAG_SteersAroundObjects = 103,                // Ativa/desativa o comportamento de desvio de baixo nível para peds e objetos
	CPED_CONFIG_FLAG_OpenDoorArmIK = 104,                      // Habilita a cinemática inversa (IK) do braço para abrir portas
	CPED_CONFIG_FLAG_ForceReload = 105,                        // Força a recarga da arma atual
	CPED_CONFIG_FLAG_DontActivateRagdollFromVehicleImpact = 106, // Bloqueia ativação de ragdoll ao ser atingido por veículo
	CPED_CONFIG_FLAG_DontActivateRagdollFromBulletImpact = 107,  // Bloqueia ativação de ragdoll ao ser atingido por bala
	CPED_CONFIG_FLAG_DontActivateRagdollFromExplosions = 108,    // Bloqueia ativação de ragdoll ao ser atingido por explosão
	CPED_CONFIG_FLAG_DontActivateRagdollFromFire = 109,          // Bloqueia ativação de ragdoll ao ser incendiado
	CPED_CONFIG_FLAG_DontActivateRagdollFromElectrocution = 110, // Bloqueia ativação de ragdoll ao ser eletrocutado
	CPED_CONFIG_FLAG_IsBeingDraggedToSafety = 111,             // O ped está sendo arrastado para segurança
	CPED_CONFIG_FLAG_HasBeenDraggedToSafety = 112,             // O ped já foi arrastado para segurança
	CPED_CONFIG_FLAG_KeepWeaponHolsteredUnlessFired = 113,     // Ignora a criação do objeto da arma a menos que seja disparada
	CPED_CONFIG_FLAG_ForceScriptControlledKnockout = 114,      // Força um estado de nocaute corpo a corpo na vítima
	CPED_CONFIG_FLAG_FallOutOfVehicleWhenKilled = 115,         // Força o ped a cair do veículo quando morto
	CPED_CONFIG_FLAG_GetOutBurningVehicle = 116,               // O ped escapará de um veículo em chamas
	CPED_CONFIG_FLAG_BumpedByPlayer = 117,                     // O ped foi atingido pelo jogador
	CPED_CONFIG_FLAG_RunFromFiresAndExplosions = 118,          // O ped fugirá de fogos ou explosões potenciais
	CPED_CONFIG_FLAG_TreatAsPlayerDuringTargeting = 119,       // O ped recebe o mesmo bônus de pontuação que o jogador no sistema de mira
	CPED_CONFIG_FLAG_IsHandCuffed = 120,                       // O ped está algemado
	CPED_CONFIG_FLAG_IsAnkleCuffed = 121,                      // O ped está com algemas de tornozelo
	CPED_CONFIG_FLAG_DisableMelee = 122,                       // Desativa o combate corpo a corpo para o ped
	CPED_CONFIG_FLAG_DisableUnarmedDrivebys = 123,             // Desativa provocações de driveby desarmado
	CPED_CONFIG_FLAG_JustGetsPulledOutWhenElectrocuted = 124,  // MP: ao ser eletrocutado, o jogador que roubar o veículo apenas o puxará para fora
	CPED_CONFIG_FLAG_UNUSED_REPLACE_ME = 125,                  // Não utilizado
	CPED_CONFIG_FLAG_WillNotHotwireLawEnforcementVehicle = 126, // Não fará ligação direta em veículos policiais
	CPED_CONFIG_FLAG_WillCommandeerRatherThanJack = 127,       // Tentará requisitar o veículo em vez de roubá-lo, se possível
	CPED_CONFIG_FLAG_CanBeAgitated = 128,                      // Responderá a eventos de agitação
	CPED_CONFIG_FLAG_ForcePedToFaceLeftInCover = 129,          // Força o ped a virar para a esquerda em cobertura
	CPED_CONFIG_FLAG_ForcePedToFaceRightInCover = 130,         // Força o ped a virar para a direita em cobertura
	CPED_CONFIG_FLAG_BlockPedFromTurningInCover = 131,         // O ped não virará em cobertura (exceto se forçado)
	CPED_CONFIG_FLAG_KeepRelationshipGroupAfterCleanUp = 132,  // Mantém o grupo de relacionamento após a limpeza da missão
	CPED_CONFIG_FLAG_ForcePedToBeDragged = 133,                // Força o ped a tentar abrir a porta travada para ser arrastado pelo veículo
	CPED_CONFIG_FLAG_PreventPedFromReactingToBeingJacked = 134, // O ped não reage ao ser roubado
	CPED_CONFIG_FLAG_IsScuba = 135,                            // O ped está equipado para mergulho (scuba)
	CPED_CONFIG_FLAG_WillArrestRatherThanJack = 136,           // Para policiais prendendo peds em veículos
	CPED_CONFIG_FLAG_RemoveDeadExtraFarAway = 137,             // O jogador deve estar mais longe para remover este corpo morto
	CPED_CONFIG_FLAG_RidingTrain = 138,                        // O ped está andando de trem
	CPED_CONFIG_FLAG_ArrestResult = 139,                       // Indica se a tarefa de prisão foi bem-sucedida
	CPED_CONFIG_FLAG_CanAttackFriendly = 140,                  // Permite atacar peds aliados
	CPED_CONFIG_FLAG_WillJackAnyPlayer = 141,                  // Pode roubar o veículo de qualquer outro jogador (MP)
	CPED_CONFIG_FLAG_BumpedByPlayerVehicle = 142,              // O ped foi atingido por um veículo do jogador
	CPED_CONFIG_FLAG_DodgedPlayerVehicle = 143,                // O ped acabou de esquivar de um veículo do jogador
	CPED_CONFIG_FLAG_WillJackWantedPlayersRatherThanStealCar = 144, // Roubará passageiros procurados em vez de apenas o carro (cops prendendo criminosos - MP)
	CPED_CONFIG_FLAG_NoCopWantedAggro = 145,                   // Se definido, ignora o código que tornaria a polícia extra agressiva
	CPED_CONFIG_FLAG_DisableLadderClimbing = 146,              // O ped não escaneará ou subirá escadas
	CPED_CONFIG_FLAG_StairsDetected = 147,                     // O ped detectou escadas
	CPED_CONFIG_FLAG_SlopeDetected = 148,                      // O ped detectou um declive/rampa
	CPED_CONFIG_FLAG_HelmetHasBeenShot = 149,                  // O capacete do ped foi danificado
	CPED_CONFIG_FLAG_CowerInsteadOfFlee = 150,                 // O ped se encolherá em vez de fugir (usado em espaços confinados)
	CPED_CONFIG_FLAG_CanActivateRagdollWhenVehicleUpsideDown = 151, // Se definido, o ped poderá entrar em ragdoll quando o veículo capotar
	CPED_CONFIG_FLAG_AlwaysRespondToCriesForHelp = 152,        // Se definido, o ped responderá a pedidos de ajuda mesmo que não seja aliado
	CPED_CONFIG_FLAG_DisableBloodPoolCreation = 153,           // Desativa a criação de poça de sangue
	CPED_CONFIG_FLAG_ShouldFixIfNoCollision = 154,             // Se definido, o ped será fixado se não houver colisão ao redor
	CPED_CONFIG_FLAG_CanPerformArrest = 155,                   // Se definido, o ped pode realizar prisões em peds que podem ser presos
	CPED_CONFIG_FLAG_CanPerformUncuff = 156,                   // Se definido, o ped pode soltar algemas de peds algemados
	CPED_CONFIG_FLAG_CanBeArrested = 157,                      // Se definido, o ped pode ser preso
	CPED_CONFIG_FLAG_MoverConstrictedByOpposingCollisions = 158, // Se definido, o motor do ped está recebendo colisões de lados opostos
	CPED_CONFIG_FLAG_PlayerPreferFrontSeatMP = 159,            // Prefere o banco da frente ao entrar em um carro com amigos (MP)
	CPED_CONFIG_FLAG_DontActivateRagdollFromImpactObject = 160,  // Não ativa ragdoll por impacto de objetos
	CPED_CONFIG_FLAG_DontActivateRagdollFromMelee = 161,         // Não ativa ragdoll por combate corpo a corpo
	CPED_CONFIG_FLAG_DontActivateRagdollFromWaterJet = 162,      // Não ativa ragdoll por jato de água
	CPED_CONFIG_FLAG_DontActivateRagdollFromDrowning = 163,      // Não ativa ragdoll por afogamento
	CPED_CONFIG_FLAG_DontActivateRagdollFromFalling = 164,       // Não ativa ragdoll por queda
	CPED_CONFIG_FLAG_DontActivateRagdollFromRubberBullet = 165,  // Não ativa ragdoll por bala de borracha
	CPED_CONFIG_FLAG_IsInjured = 166,                          // Quando verdadeiro, o ped usará conjuntos de animação e de levantar de feridos
	CPED_CONFIG_FLAG_DontEnterVehiclesInPlayersGroup = 167,    // Seguirá o jogador mas não entrará em veículos
	CPED_CONFIG_FLAG_SwimmingTasksRunning = 168,               // Tarefas de natação estão ativas (mais forte que IsSwimming)
	CPED_CONFIG_FLAG_PreventAllMeleeTaunts = 169,              // Desativa todas as provocações corpo a corpo para este ped
	CPED_CONFIG_FLAG_ForceDirectEntry = 170,                   // Força o ped a usar o ponto de entrada direta ou warp para veículos
	CPED_CONFIG_FLAG_AlwaysSeeApproachingVehicles = 171,       // Sempre verá veículos se aproximando (mesmo por trás)
	CPED_CONFIG_FLAG_CanDiveAwayFromApproachingVehicles = 172, // O ped pode mergulhar para longe de veículos se aproximando
	CPED_CONFIG_FLAG_AllowPlayerToInterruptVehicleEntryExit = 173, // Permite interromper a entrada/saída de veículos scriptada
	CPED_CONFIG_FLAG_OnlyAttackLawIfPlayerIsWanted = 174,      // Não atacará a polícia a menos que o jogador seja procurado
	CPED_CONFIG_FLAG_PlayerInContactWithKinematicPed = 175,    // Definido se o jogador colidir com um ped em modo cinemático
	CPED_CONFIG_FLAG_PlayerInContactWithSomethingOtherThanKinematicPed = 176, // Definido se o jogador colidir com algo que não seja um ped cinemático
	CPED_CONFIG_FLAG_PedsJackingMeDontGetIn = 177,             // Quem roubar o veículo deste ped não entrará nele
	CPED_CONFIG_FLAG_AdditionalRappellingPed = 178,            // Ped adicional de rapel
	CPED_CONFIG_FLAG_PedIgnoresAnimInterruptEvents = 179,      // Peds de IA não sairão precocemente de animações
	CPED_CONFIG_FLAG_IsInCustody = 180,                        // Indica que o jogador está sob custódia
	CPED_CONFIG_FLAG_ForceStandardBumpReactionThresholds = 181, // Usa limites padrão de reação a esbarrões
	CPED_CONFIG_FLAG_LawWillOnlyAttackIfPlayerIsWanted = 182,  // Só pode ser atacado pela polícia se o jogador for procurado
	CPED_CONFIG_FLAG_IsAgitated = 183,                         // O ped está agitado
	CPED_CONFIG_FLAG_PreventAutoShuffleToDriversSeat = 184,    // MP: impede passageiro de mudar automaticamente para o banco do motorista
	CPED_CONFIG_FLAG_UseKinematicModeWhenStationary = 185,     // Ativa modo cinemático quando estacionário
	CPED_CONFIG_FLAG_EnableWeaponBlocking = 186,               // Peds de IA podem usar comportamentos de bloqueio de arma
	CPED_CONFIG_FLAG_HasHurtStarted = 187,                     // A animação de dor começou
	CPED_CONFIG_FLAG_DisableHurt = 188,                        // Impede peds de entrarem em modo de combate ferido
	CPED_CONFIG_FLAG_PlayerIsWeird = 189,                      // O ped jogador gera eventos chocantes periodicamente por agir estranho
	CPED_CONFIG_FLAG_PedHadPhoneConversation = 190,            // Indica se o ped já teve uma conversa por telefone
	CPED_CONFIG_FLAG_BeganCrossingRoad = 191,                  // Indica que o ped começou a atravessar a rua
	CPED_CONFIG_FLAG_WarpIntoLeadersVehicle = 192,             // Teletransporta para dentro do veículo do líder
	CPED_CONFIG_FLAG_DoNothingWhenOnFootByDefault = 193,       // Não faz nada por padrão quando está a pé
	CPED_CONFIG_FLAG_UsingScenario = 194,                      // Definido quando o ped está usando um cenário
	CPED_CONFIG_FLAG_VisibleOnScreen = 195,                    // Definido quando o ped está visível na tela
	CPED_CONFIG_FLAG_DontCollideWithKinematic = 196,           // O ped não colidirá com outros peds cinemáticos
	CPED_CONFIG_FLAG_ActivateOnSwitchFromLowPhysicsLod = 197,  // Ativa física ao mudar de LOD baixo para regular
	CPED_CONFIG_FLAG_DontActivateRagdollOnPedCollisionWhenDead = 198, // Morto: não reativa ragdoll ao ser atingido por outro ragdoll
	CPED_CONFIG_FLAG_DontActivateRagdollOnVehicleCollisionWhenDead = 199, // Morto: não reativa ragdoll ao ser atingido por veículo
	CPED_CONFIG_FLAG_HasBeenInArmedCombat = 200,               // Definido se este ped já esteve em combate armado
	CPED_CONFIG_FLAG_UseDiminishingAmmoRate = 201,             // Define para quando queremos diminuir a munição em uma taxa mais lenta (IA sem munição infinita)
	CPED_CONFIG_FLAG_Avoidance_Ignore_All = 202,               // Este ped não desviará de ninguém
	CPED_CONFIG_FLAG_Avoidance_Ignored_by_All = 203,           // Outros peds não desviarão deste ped
	CPED_CONFIG_FLAG_Avoidance_Ignore_Group1 = 204,            // Este ped não desviará de peds marcados como grupo 1
	CPED_CONFIG_FLAG_Avoidance_Member_of_Group1 = 205,         // Este ped é marcado como membro do grupo de desvio 1
	CPED_CONFIG_FLAG_ForcedToUseSpecificGroupSeatIndex = 206,  // O ped é forçado a usar um índice de assento específico
	CPED_CONFIG_FLAG_LowPhysicsLodMayPlaceOnNavMesh = 207,     // Peds em física de baixo LOD serão colocados com os pés no navmesh
	CPED_CONFIG_FLAG_DisableExplosionReactions = 208,          // Desativa todas as reações a explosões
	CPED_CONFIG_FLAG_DodgedPlayer = 209,                       // Indica se este ped acabou de esquivar de um jogador
	CPED_CONFIG_FLAG_WaitingForPlayerControlInterrupt = 210,   // Definido quando o jogador assume um ped de IA mas mantém sua tarefa scriptada
	CPED_CONFIG_FLAG_ForcedToStayInCover = 211,                // O ped não sairá da cobertura (nem para atirar)
	CPED_CONFIG_FLAG_GeneratesSoundEvents = 212,               // Este ped gera eventos sonoros?
	CPED_CONFIG_FLAG_ListensToSoundEvents = 213,               // Este ped tem a habilidade de responder a eventos sonoros?
	CPED_CONFIG_FLAG_AllowToBeTargetedInAVehicle = 214,        // O ped pode ser alvo enquanto estiver dentro de um veículo
	CPED_CONFIG_FLAG_WaitForDirectEntryPointToBeFreeWhenExiting = 215, // Espera o ponto de entrada direta ficar livre ao sair
	CPED_CONFIG_FLAG_OnlyRequireOnePressToExitVehicle = 216,   // Requer apenas um toque para sair do veículo
	CPED_CONFIG_FLAG_ForceExitToSkyDive = 217,                 // Força a saída para queda livre (paraquedas)
	CPED_CONFIG_FLAG_SteersAroundVehicles = 218,               // Ativa/desativa desvio de baixo nível em torno de veículos
	CPED_CONFIG_FLAG_AllowPedInVehiclesOverrideTaskFlags = 219, // Permite colocar peds em veículos mesmo que a tarefa normal desautorize
	CPED_CONFIG_FLAG_DontEnterLeadersVehicle = 220,            // O ped não entrará no veículo do líder
	CPED_CONFIG_FLAG_DisableExitToSkyDive = 221,               // Desativa a saída para queda livre
	CPED_CONFIG_FLAG_ScriptHasDisabledCollision = 222,         // Colisão desativada via script (mantém contra explosões e armas)
	CPED_CONFIG_FLAG_UseAmbientModelScaling = 223,             // O ped é desenhado com escala aleatória entre [0.5, 1.0]
	CPED_CONFIG_FLAG_DontWatchFirstOnNextHurryAway = 224,      // Sai apressado sem olhar para trás na próxima vez
	CPED_CONFIG_FLAG_DisablePotentialToBeWalkedIntoResponse = 225, // Faz com que o evento de "quase esbarrar" não afete o ped
	CPED_CONFIG_FLAG_DisablePedAvoidance = 226,                // O ped não desviará de outros peds enquanto navega
	CPED_CONFIG_FLAG_ForceRagdollUponDeath = 227,              // Quando o ped morre, entra em ragdoll imediatamente
	CPED_CONFIG_FLAG_CanLosePropsOnDamage = 228,               // Props como óculos podem cair ao receber dano
	CPED_CONFIG_FLAG_DisablePanicInVehicle = 229,              // Desativa pânico dentro do veículo
	CPED_CONFIG_FLAG_AllowedToDetachTrailer = 230,             // Permite que este ped desanexe trailers de veículos
	CPED_CONFIG_FLAG_HasShotBeenReactedToFromFront = 231,      // Reagiu a tiro vindo da frente
	CPED_CONFIG_FLAG_HasShotBeenReactedToFromBack = 232,       // Reagiu a tiro vindo de trás
	CPED_CONFIG_FLAG_HasShotBeenReactedToFromLeft = 233,       // Reagiu a tiro vindo da esquerda
	CPED_CONFIG_FLAG_HasShotBeenReactedToFromRight = 234,      // Reagiu a tiro vindo da direita
	CPED_CONFIG_FLAG_AllowBlockDeadPedRagdollActivation = 235, // Permite bloquear a ativação de ragdoll em peds mortos
	CPED_CONFIG_FLAG_IsHoldingProp = 236,                      // O ped está segurando um prop
	CPED_CONFIG_FLAG_BlocksPathingWhenDead = 237,              // O corpo morto bloqueia todos os modos de navegação
	CPED_CONFIG_FLAG_ForcePlayNormalScenarioExitOnNextScriptCommand = 238, // Força a saída normal de cenário no próximo comando de script
	CPED_CONFIG_FLAG_ForcePlayImmediateScenarioExitOnNextScriptCommand = 239, // Força a saída imediata de cenário no próximo comando de script
	CPED_CONFIG_FLAG_ForceSkinCharacterCloth = 240,            // Força o vestuário do personagem a ser processado imediatamente
	CPED_CONFIG_FLAG_LeaveEngineOnWhenExitingVehicles = 241,   // Deixa o motor ligado ao sair de veículos
	CPED_CONFIG_FLAG_PhoneDisableTextingAnimations = 242,      // Desativa animações de digitar no celular
	CPED_CONFIG_FLAG_PhoneDisableTalkingAnimations = 243,      // Desativa animações de falar no celular
	CPED_CONFIG_FLAG_PhoneDisableCameraAnimations = 244,       // Desativa animações de câmera no celular
	CPED_CONFIG_FLAG_DisableBlindFiringInShotReactions = 245,  // Impede o ped de disparar às cegas durante reações a tiros
	CPED_CONFIG_FLAG_AllowNearbyCoverUsage = 246,              // Permite que outros peds usem cobertura próxima que seria rejeitada
	CPED_CONFIG_FLAG_InStrafeTransition = 247,                 // Em transição de strafe (movimento lateral)
	CPED_CONFIG_FLAG_CanPlayInCarIdles = 248,                  // Permite animações de ócio dentro do carro
	CPED_CONFIG_FLAG_CanAttackNonWantedPlayerAsLaw = 249,      // Peds de lei ignoram se o jogador é procurado e continuam atacando
	CPED_CONFIG_FLAG_WillTakeDamageWhenVehicleCrashes = 250,   // O ped recebe dano quando o veículo em que está colide
	CPED_CONFIG_FLAG_AICanDrivePlayerAsRearPassenger = 251,    // Se este ped de IA estiver dirigindo, o jogador entra como passageiro traseiro ao tocar para entrar
	CPED_CONFIG_FLAG_PlayerCanJackFriendlyPlayers = 252,       // Se um jogador aliado estiver dirigindo, o jogador entra como passageiro ao tocar ou rouba ao segurar
	CPED_CONFIG_FLAG_OnStairs = 253,                           // O ped está em escadas?
	CPED_CONFIG_FLAG_SimulatingAiming = 254,                   // Simulando o botão de mira para o jogador até detecção de entrada
	CPED_CONFIG_FLAG_AIDriverAllowFriendlyPassengerSeatEntry = 255, // Se este ped de IA estiver dirigindo, permite que jogadores entrem nos assentos de passageiros
	CPED_CONFIG_FLAG_ParentCarIsBeingRemoved = 256,            // Definido se o carro onde o ped está está sendo removido (evita verificação de desanexação cara)
	CPED_CONFIG_FLAG_AllowMissionPedToUseInjuredMovement = 257, // Permite que peds de missão usem clipes de movimento de feridos
	CPED_CONFIG_FLAG_CanLoseHelmetOnDamage = 258,              // O capacete pode cair ao receber um tiro na cabeça
	CPED_CONFIG_FLAG_NeverDoScenarioExitProbeChecks = 259,     // Ignora verificações de sonda contra o ambiente ao sair de cenários
	CPED_CONFIG_FLAG_SuppressLowLODRagdollSwitchWhenCorpseSettles = 260, // Suprime a mudança automática para ragdoll de baixo LOD ao morrer
	CPED_CONFIG_FLAG_PreventUsingLowerPrioritySeats = 261,     // Impede o uso de certos assentos (como pendurar na lateral do veículo)
	CPED_CONFIG_FLAG_JustLeftVehicleNeedsReset = 262,          // Definido ao sair do veículo para limpar a desativação de colisão
	CPED_CONFIG_FLAG_TeleportIfCantReachPlayer = 263,          // Teletransporta se o ped estiver seguindo o jogador e ficar preso
	CPED_CONFIG_FLAG_PedsInVehiclePositionNeedsReset = 264,    // Ped estava sendo roubado/morto mas não está mais; garante que ele volte ao assento
	CPED_CONFIG_FLAG_PedsFullyInSeat = 265,                    // O ped está totalmente no assento (definido após o reset de posição)
	CPED_CONFIG_FLAG_AllowPlayerLockOnIfFriendly = 266,        // Permite trava de mira se o ped for aliado do jogador
	CPED_CONFIG_FLAG_UseCameraHeadingForDesiredDirectionLockOnTest = 267, // Força direção da câmera para teste de rumo se direção desejada estiver definida
	CPED_CONFIG_FLAG_TeleportToLeaderVehicle = 268,            // Teletransporta para o veículo do líder se demorar muito para entrar
	CPED_CONFIG_FLAG_Avoidance_Ignore_WeirdPedBuffer = 269,    // Não dá buffer extra para peds "estranhos"
	CPED_CONFIG_FLAG_OnStairSlope = 270,                       // O ped está em um declive de escada?
	CPED_CONFIG_FLAG_HasPlayedNMGetup = 271,                   // O ped já se levantou de um estado NM (Euphoria) pelo menos uma vez
	CPED_CONFIG_FLAG_DontBlipCop = 272,                        // O sistema de procurado não deve criar ícone no radar para este ped
	CPED_CONFIG_FLAG_SpawnedAtExtendedRangeScenario = 273,     // Definido se o ped nasceu em um cenário de longo alcance
	CPED_CONFIG_FLAG_WalkAlongsideLeaderWhenClose = 274,       // Caminha ao lado do líder do grupo se estiver perto o suficiente
	CPED_CONFIG_FLAG_KillWhenTrapped = 275,                    // Mata peds de missão que ficam presos (ex: debaixo de objetos) e não conseguem levantar
	CPED_CONFIG_FLAG_EdgeDetected = 276,                       // O ped detectou uma beirada/borda?
	CPED_CONFIG_FLAG_AlwaysWakeUpPhysicsOfIntersectedPeds = 277, // Ativa física em qualquer ped que esteja dentro da cápsula deste ped
	CPED_CONFIG_FLAG_EquippedAmbientLoadOutWeapon = 278,       // Impede que o ped guarde a arma de carga ambiente equipada ao nascer
	CPED_CONFIG_FLAG_AvoidTearGas = 279,                       // O ped evitará gás lacrimogêneo
	CPED_CONFIG_FLAG_StoppedSpeechUponFreezing = 280,          // Limpa áudio de fala após o ped ser congelado
	CPED_CONFIG_FLAG_DisableGoToWritheWhenInjured = 281,       // Impede que o ped entre em estado de agonia no chão (ex: tiros de taser não matam em um hit)
	CPED_CONFIG_FLAG_OnlyUseForcedSeatWhenEnteringHeliInGroup = 282, // Usa apenas o assento forçado ao entrar em helicópteros como parte de um grupo
	CPED_CONFIG_FLAG_ThrownFromVehicleDueToExhaustion = 283,   // Ped caiu da moto por cansaço (usado para escalar dano de ragdoll)
	CPED_CONFIG_FLAG_UpdateEnclosedSearchRegion = 284,         // O ped atualizará suas regiões de busca fechadas
	CPED_CONFIG_FLAG_DisableWeirdPedEvents = 285,              // Desativa eventos de peds estranhos
	CPED_CONFIG_FLAG_ShouldChargeNow = 286,                    // O ped deve avançar imediatamente se estiver em combate (limpo após avançar)
	CPED_CONFIG_FLAG_RagdollingOnBoat = 287,                   // Impede processamento de flutuação em peds em ragdoll dentro de barcos
	CPED_CONFIG_FLAG_HasBrandishedWeapon = 288,                // O ped exibiu/brandiu a arma?
	CPED_CONFIG_FLAG_AllowMinorReactionsAsMissionPed = 289,    // Peds de missão reagirão a eventos menores (ex: ser atingido por veículo)
	CPED_CONFIG_FLAG_BlockDeadBodyShockingEventsWhenDead = 290, // Impede que o ped gere eventos de choque de corpo morto ao morrer
	CPED_CONFIG_FLAG_PedHasBeenSeen = 291,                     // Verdadeiro se o ped foi visível para o jogador
	CPED_CONFIG_FLAG_PedIsInReusePool = 292,                   // O ped está atualmente no pool de reutilização
	CPED_CONFIG_FLAG_PedWasReused = 293,                       // O ped estava no pool de reutilização e foi reutilizado
	CPED_CONFIG_FLAG_DisableShockingEvents = 294,              // Desativa eventos chocantes para este ped
	CPED_CONFIG_FLAG_MovedUsingLowLodPhysicsSinceLastActive = 295, // Definido para peds que se moveram usando física de baixo LOD
	CPED_CONFIG_FLAG_NeverReactToPedOnRoof = 296,              // O ped não reagirá a peds no telhado
	CPED_CONFIG_FLAG_ForcePlayFleeScenarioExitOnNextScriptCommand = 297, // Força saída de fuga de cenário no próximo comando de script
	CPED_CONFIG_FLAG_JustBumpedIntoVehicle = 298,              // Definido para peds que acabaram de esbarrar em um veículo
	CPED_CONFIG_FLAG_DisableShockingDrivingOnPavementEvents = 299, // Desativa eventos de choque por dirigir na calçada
	CPED_CONFIG_FLAG_ShouldThrowSmokeNow = 300,                // O ped deve jogar uma granada de fumaça imediatamente (limpo após jogar)
	CPED_CONFIG_FLAG_DisablePedConstraints = 301,              // Garante que o ped tenha ou não suas restrições de controle
	CPED_CONFIG_FLAG_ForceInitialPeekInCover = 302,            // O ped espiará uma vez antes de atirar em cobertura (limpo após espiar)
	CPED_CONFIG_FLAG_CreatedByDispatch = 303,                  // Criado por sistemas de despacho (geralmente policiais)
	CPED_CONFIG_FLAG_PointGunLeftHandSupporting = 304,         // NM: mão de suporte quebrou do contato com a arma
	CPED_CONFIG_FLAG_DisableJumpingFromVehiclesAfterLeader = 305, // O ped não pulará do veículo após o líder do grupo
	CPED_CONFIG_FLAG_DontActivateRagdollFromPlayerPedImpact = 306, // Bloqueia ragdoll por esbarrões animados do jogador
	CPED_CONFIG_FLAG_DontActivateRagdollFromAiRagdollImpact = 307, // Bloqueia ragdoll por colisões com peds de IA em ragdoll
	CPED_CONFIG_FLAG_DontActivateRagdollFromPlayerRagdollImpact = 308, // Bloqueia ragdoll por colisões com jogador em ragdoll
	CPED_CONFIG_FLAG_DisableQuadrupedSpring = 309,             // Desativa processamento de mola quadruped ao estabilizar de um ragdoll
	CPED_CONFIG_FLAG_IsInCluster = 310,                        // O ped está atualmente em um grupo/cluster
	CPED_CONFIG_FLAG_ShoutToGroupOnPlayerMelee = 311,          // O ped gritará a posição do alvo ao ser atacado corpo a corpo pelo jogador
	CPED_CONFIG_FLAG_IgnoredByAutoOpenDoors = 312,             // Ignorado por portas de abertura automática
	CPED_CONFIG_FLAG_PreferInjuredGetup = 313,                 // Prefere animação de levantar ferido após estado NM
	CPED_CONFIG_FLAG_ForceIgnoreMeleeActiveCombatant = 314,    // Ignora papel de combatente corpo a corpo ativo (força para suporte ou inativo)
	CPED_CONFIG_FLAG_CheckLoSForSoundEvents = 315,             // Ignora eventos sonoros de entidades que não pode ver
	CPED_CONFIG_FLAG_JackedAbandonedCar = 316,                 // Criado para roubar um carro ambiente abandonado
	CPED_CONFIG_FLAG_CanSayFollowedByPlayerAudio = 317,        // Pode reproduzir falas de ser seguido pelo jogador
	CPED_CONFIG_FLAG_ActivateRagdollFromMinorPlayerContact = 318, // Ativa ragdoll assim que tocado pelo jogador (ignora velocidade)
	CPED_CONFIG_FLAG_HasPortablePickupAttached = 319,          // O ped está carregando um pickup portátil
	CPED_CONFIG_FLAG_ForcePoseCharacterCloth = 320,            // Aplica pose padrão de vestuário ao ser criado
	CPED_CONFIG_FLAG_HasClothCollisionBounds = 321,            // O ped usa limites de colisão de vestuário
	CPED_CONFIG_FLAG_HasHighHeels = 322,                       // O ped está usando salto alto
	CPED_CONFIG_FLAG_TreatAsAmbientPedForDriverLockOn = 323,   // Força o jogador a tratar este ped como alvo ambiente ao dirigir
	CPED_CONFIG_FLAG_DontBehaveLikeLaw = 324,                  // Impede peds de segurança de agirem como polícia (não reportam posição, etc.)
	CPED_CONFIG_FLAG_SpawnedAtScenario = 325,                  // O ped foi originalmente criado em um ponto de cenário
	CPED_CONFIG_FLAG_DisablePoliceInvestigatingBody = 326,     // Polícia não investigará o corpo deste ped
	CPED_CONFIG_FLAG_DisableWritheShootFromGround = 327,       // O ped não atirará enquanto estiver em agonia no chão
	CPED_CONFIG_FLAG_LowerPriorityOfWarpSeats = 328,           // Menor prioridade para assentos de teletransporte (Warp)
	CPED_CONFIG_FLAG_DisableTalkTo = 329,                      // Desativa interação de fala (D-Pad Right)
	CPED_CONFIG_FLAG_DontBlip = 330,                           // Impede que o ped seja marcado no radar pelo sistema de procurado
	CPED_CONFIG_FLAG_IsSwitchingWeapon = 331,                  // O ped está executando a tarefa de troca de arma
	CPED_CONFIG_FLAG_IgnoreLegIkRestrictions = 332,            // Ignora restrições de IK de perna para peds não-jogadores
	CPED_CONFIG_FLAG_ScriptForceNoTimesliceIntelligenceUpdate = 333, // Inteligência nunca será atualizada via timeslicing
	CPED_CONFIG_FLAG_JackedOutOfMyVehicle = 334,               // O ped foi retirado à força de seu veículo
	CPED_CONFIG_FLAG_WentIntoCombatAfterBeingJacked = 335,     // O ped entrou em combate após ser retirado do veículo
	CPED_CONFIG_FLAG_DontActivateRagdollForVehicleGrab = 336,  // Bloqueia ragdoll ao agarrar portas de veículos
	CPED_CONFIG_FLAG_ForcePackageCharacterCloth = 337,         // Força empacotamento de vestuário ao ser criado
	CPED_CONFIG_FLAG_DontRemoveWithValidOrder = 338,           // Não remove o ped se houver uma ordem válida
	CPED_CONFIG_FLAG_AllowTaskDoNothingTimeslicing = 339,      // Permite timeslicing na tarefa de não fazer nada
	CPED_CONFIG_FLAG_ForcedToStayInCoverDueToPlayerSwitch = 340, // Forçado a ficar em cobertura devido à troca de personagem do jogador
	CPED_CONFIG_FLAG_ForceProneCharacterCloth = 341,           // Define vestuário em estado deitado ao ser criado
	CPED_CONFIG_FLAG_NotAllowedToJackAnyPlayers = 342,         // Não permitido roubar veículos de jogadores
	CPED_CONFIG_FLAG_InToStrafeTransition = 343,               // Em transição para modo lateral (strafe)
	CPED_CONFIG_FLAG_KilledByStandardMelee = 344,              // Morto por ataque corpo a corpo padrão
	CPED_CONFIG_FLAG_AlwaysLeaveTrainUponArrival = 345,        // Sempre sai do trem ao chegar em uma estação
	CPED_CONFIG_FLAG_ForcePlayDirectedNormalScenarioExitOnNextScriptCommand = 346, // Força saída normal dirigida de cenário
	CPED_CONFIG_FLAG_OnlyWritheFromWeaponDamage = 347,         // Só entra em agonia por dano de arma (ignora impactos leves de veículos)
	CPED_CONFIG_FLAG_UseSloMoBloodVfx = 348,                   // Usa efeitos de sangue em câmera lenta
	CPED_CONFIG_FLAG_EquipJetpack = 349,                       // Equipar jetpack se houver no inventário
	CPED_CONFIG_FLAG_PreventDraggedOutOfCarThreatResponse = 350, // Sem resposta de ameaça ao ser arrastado para fora do carro
	CPED_CONFIG_FLAG_ScriptHasCompletelyDisabledCollision = 351, // Colisão completamente desativada via script
	CPED_CONFIG_FLAG_NeverDoScenarioNavChecks = 352,           // O ped não verificará navmesh ao sair de seu cenário
	CPED_CONFIG_FLAG_ForceSynchronousScenarioExitChecking = 353, // O ped verificará sincronamente a localização de saída do cenário em um frame
	CPED_CONFIG_FLAG_ThrowingGrenadeWhileAiming = 354,         // Definido ao jogar granada enquanto mira
	CPED_CONFIG_FLAG_HeadbobToRadioEnabled = 355,              // Habilita balanço de cabeça conforme o rádio
	CPED_CONFIG_FLAG_ForceDeepSurfaceCheck = 356,              // Força verificação de superfície profunda (neve, lama, etc.) independente da distância da câmera
	CPED_CONFIG_FLAG_DisableDeepSurfaceAnims = 357,            // Desativa animações de superfície profunda para não desacelerar o ped
	CPED_CONFIG_FLAG_DontBlipNotSynced = 358,                  // Não marca no radar (não sincronizado na rede)
	CPED_CONFIG_FLAG_IsDuckingInVehicle = 359,                 // O ped está agachado dentro de um veículo
	CPED_CONFIG_FLAG_PreventAutoShuffleToTurretSeat = 360,     // Impede mudança automática para o assento da torre
	CPED_CONFIG_FLAG_DisableEventInteriorStatusCheck = 361,    // Desativa a verificação de status interior para ignorar eventos externos
	CPED_CONFIG_FLAG_HasReserveParachute = 362,                // O ped tem um paraquedas reserva
	CPED_CONFIG_FLAG_UseReserveParachute = 363,                // Usa as configurações do paraquedas reserva
	CPED_CONFIG_FLAG_TreatDislikeAsHateWhenInCombat = 364,     // Trata peds que não gosta como odiados durante o combate
	CPED_CONFIG_FLAG_OnlyUpdateTargetWantedIfSeen = 365,       // Só atualiza o nível de procurado ou radar se o alvo for visto
	CPED_CONFIG_FLAG_AllowAutoShuffleToDriversSeat = 366,      // Permite mudança automática para o assento do motorista se estiver vago
	CPED_CONFIG_FLAG_DontActivateRagdollFromSmokeGrenade = 367, // Bloqueia ragdoll por dano de granada de fumaça
	CPED_CONFIG_FLAG_LinkMBRToOwnerOnChain = 368,              // Tenta corresponder à velocidade do dono ao seguir uma cadeia de cenário
	CPED_CONFIG_FLAG_AmbientFriendBumpedByPlayer = 369,        // O jogador esbarrou em um aliado ambiente
	CPED_CONFIG_FLAG_AmbientFriendBumpedByPlayerVehicle = 370, // O jogador atropelou/esbarrou com veículo em um aliado ambiente
	CPED_CONFIG_FLAG_InFPSUnholsterTransition = 371,           // Em transição de saque de arma em primeira pessoa (FPS)
	CPED_CONFIG_FLAG_PreventReactingToSilencedCloneBullets = 372, // Impede reação a balas silenciadas de clones de rede
	CPED_CONFIG_FLAG_DisableInjuredCryForHelpEvents = 373,     // Bloqueia criação de eventos de grito de ajuda por ferimento
	CPED_CONFIG_FLAG_NeverLeaveTrain = 374,                    // Impede que peds saiam de trens
	CPED_CONFIG_FLAG_DontDropJetpackOnDeath = 375,             // Não solta o jetpack equipado ao morrer
	CPED_CONFIG_FLAG_UseFPSUnholsterTransitionDuringCombatRoll = 376, // Usa transição de saque FPS durante rolamento de combate
	CPED_CONFIG_FLAG_ExitingFPSCombatRoll = 377,               // Saindo do rolamento de combate em modo FPS
	CPED_CONFIG_FLAG_ScriptHasControlOfPlayer = 378,           // Script tem controle total sobre o movimento do jogador
	CPED_CONFIG_FLAG_PlayFPSIdleFidgetsForProjectile = 379,    // Toca animações de ócio para projéteis em FPS
	CPED_CONFIG_FLAG_DisableAutoEquipHelmetsInBikes = 380,     // Desativa equipar capacete automaticamente em motos
	CPED_CONFIG_FLAG_DisableAutoEquipHelmetsInAircraft = 381,  // Desativa equipar capacete automaticamente em aeronaves
	CPED_CONFIG_FLAG_WasPlayingFPSGetup = 382,                 // Estava tocando animação de levantar em FPS
	CPED_CONFIG_FLAG_WasPlayingFPSMeleeActionResult = 383,     // Estava tocando animação de resultado de ataque corpo a corpo em FPS
	CPED_CONFIG_FLAG_PreferNoPriorityRemoval = 384,            // Prefere não ser removido por prioridade, a menos que necessário
	CPED_CONFIG_FLAG_FPSFidgetsAbortedOnFire = 385,            // Animações de ócio FPS abortadas porque o jogador atirou
	CPED_CONFIG_FLAG_ForceFPSIKWithUpperBodyAnim = 386,        // Força IK em FPS com animações da parte superior do corpo
	CPED_CONFIG_FLAG_SwitchingCharactersInFirstPerson = 387,   // Trocando de personagem em modo primeira pessoa
	CPED_CONFIG_FLAG_IsClimbingLadder = 388,                   // O ped está subindo uma escada
	CPED_CONFIG_FLAG_HasBareFeet = 389,                        // O ped está descalço (muda sons de passos)
	CPED_CONFIG_FLAG_UNUSED_REPLACE_ME_2 = 390,                // Não utilizado
	CPED_CONFIG_FLAG_GoOnWithoutVehicleIfItIsUnableToGetBackToRoad = 391, // Força o ped a abandonar o veículo se não puder voltar à estrada
	CPED_CONFIG_FLAG_BlockDroppingHealthSnacksOnDeath = 392,   // Impede o ped de soltar itens de cura ao morrer
	CPED_CONFIG_FLAG_ResetLastVehicleOnVehicleExit = 393,      // Reseta o ponteiro do último veículo ao sair dele
	CPED_CONFIG_FLAG_ForceThreatResponseToNonFriendToFriendMeleeActions = 394, // Força resposta de ameaça a ataques corpo a corpo entre aliados e não-aliados
	CPED_CONFIG_FLAG_DontRespondToRandomPedsDamage = 395,      // Não responde a dano causado a peds aleatórios
	CPED_CONFIG_FLAG_AllowContinuousThreatResponseWantedLevelUpdates = 396, // Permite atualizações contínuas de nível de procurado na resposta de ameaça
	CPED_CONFIG_FLAG_KeepTargetLossResponseOnCleanup = 397,    // Não reseta a resposta de perda de alvo durante a limpeza
	CPED_CONFIG_FLAG_PlayersDontDragMeOutOfCar = 398,          // Impede que jogadores (mas não IA) arrastem o ped para fora do carro
	CPED_CONFIG_FLAG_BroadcastRepondedToThreatWhenGoingToPointShooting = 399, // Transmite resposta a ameaça ao começar a atirar enquanto se move para um ponto
	CPED_CONFIG_FLAG_IgnorePedTypeForIsFriendlyWith = 400,     // Ignora o tipo de ped ao verificar amizade (ex: policiais nem sempre são aliados)
	CPED_CONFIG_FLAG_TreatNonFriendlyAsHateWhenInCombat = 401, // Trata qualquer ped não aliado como odiado durante combate
	CPED_CONFIG_FLAG_DontLeaveVehicleIfLeaderNotInVehicle = 402, // Suprime a saída do veículo se o líder não estiver nele
	CPED_CONFIG_FLAG_ChangeFromPermanentToAmbientPopTypeOnMigration = 403, // Muda o tipo de ped de permanente para ambiente durante migração de rede
	CPED_CONFIG_FLAG_AllowMeleeReactionIfMeleeProofIsOn = 404, // Permite reação corpo a corpo mesmo que o ped seja imune a dano corpo a corpo
	CPED_CONFIG_FLAG_UsingLowriderLeans = 405,                 // Usando inclinações de lowrider devido à suspensão modificada
	CPED_CONFIG_FLAG_UsingAlternateLowriderLeans = 406,        // Usando inclinações alternativas de lowrider (braço na janela)
	CPED_CONFIG_FLAG_UseNormalExplosionDamageWhenBlownUpInVehicle = 407, // Recebe dano de explosão normal em vez de morte instantânea ao explodir veículo
	CPED_CONFIG_FLAG_DisableHomingMissileLockForVehiclePedInside = 408, // Impede trava de mísseis teleguiados no veículo onde o ped está
	CPED_CONFIG_FLAG_DisableTakeOffScubaGear = 409,            // Impede que o ped tire o equipamento de mergulho
	CPED_CONFIG_FLAG_IgnoreMeleeFistWeaponDamageMult = 410,    // Ignora multiplicadores de dano de armas de punho (ex: soco inglês)
	CPED_CONFIG_FLAG_LawPedsCanFleeFromNonWantedPlayer = 411,  // Peds de lei podem fugir mesmo que o jogador não seja procurado
	CPED_CONFIG_FLAG_ForceBlipSecurityPedsIfPlayerIsWanted = 412, // Força ícones de peds de segurança no mapa se o jogador for procurado
	CPED_CONFIG_FLAG_IsHolsteringWeapon = 413,                 // O ped está guardando a arma atual mas ainda não começou a sacar a próxima
	CPED_CONFIG_FLAG_UseGoToPointForScenarioNavigation = 414,  // Não usa navmesh para navegar até pontos de cenário (usado em iates)
	CPED_CONFIG_FLAG_DontClearLocalPassengersWantedLevel = 415, // Não limpa nível de procurado de passageiros locais ao limpar de outros no carro
	CPED_CONFIG_FLAG_BlockAutoSwapOnWeaponPickups = 416,       // Bloqueia troca automática de arma ao coletar pickups
	CPED_CONFIG_FLAG_ThisPedIsATargetPriorityForAI = 417,      // Aumenta a pontuação de alvo para a IA focar neste ped
	CPED_CONFIG_FLAG_IsSwitchingHelmetVisor = 418,             // O ped está trocando a posição da viseira do capacete
	CPED_CONFIG_FLAG_ForceHelmetVisorSwitch = 419,             // Força a troca da viseira do capacete se possível
	CPED_CONFIG_FLAG_IsPerformingVehicleMelee = 420,           // O ped está realizando um ataque corpo a corpo a partir de um veículo
	CPED_CONFIG_FLAG_UseOverrideFootstepPtFx = 421,            // O ped usa efeitos de passos personalizados
	CPED_CONFIG_FLAG_DisableVehicleCombat = 422,               // Desativa combate em veículos
	CPED_CONFIG_FLAG_TreatAsFriendlyForTargetingAndDamage = 423, // Impede trava de mira e dano contra este ped (tratado como aliado)
	CPED_CONFIG_FLAG_AllowBikeAlternateAnimations = 424,       // Permite animações alternativas em motocicletas
	CPED_CONFIG_FLAG_TreatAsFriendlyForTargetingAndDamageNonSynced = 425, // Tratado como aliado (não sincronizado na rede)
	CPED_CONFIG_FLAG_UseLockpickVehicleEntryAnimations = 426,  // Usa animações de gazua (lockpick) ao arrombar veículos
	CPED_CONFIG_FLAG_IgnoreInteriorCheckForSprinting = 427,    // Permite correr em interiores mesmo que marcado para impedir
	CPED_CONFIG_FLAG_SwatHeliSpawnWithinLastSpottedLocation = 428, // Helicópteros da SWAT nascem no último local avistado em vez de na posição atual
	CPED_CONFIG_FLAG_DisableStartEngine = 429,                 // Impede o ped de ligar o motor do veículo
	CPED_CONFIG_FLAG_IgnoreBeingOnFire = 430,                  // O ped ignora estar em chamas (não foge nem reage)
	CPED_CONFIG_FLAG_DisableTurretOrRearSeatPreference = 431,  // Desativa preferência por assento de torre ou traseiro para o jogador local
	CPED_CONFIG_FLAG_DisableWantedHelicopterSpawning = 432,    // Impede o nascimento de helicópteros de perseguição para este alvo
	CPED_CONFIG_FLAG_UseTargetPerceptionForCreatingAimedAtEvents = 433, // Só gera eventos de "sendo mirado" se o alvo tiver percepção real do atirador
	CPED_CONFIG_FLAG_DisableHomingMissileLockon = 434,         // Impede trava de mísseis teleguiados neste ped
	CPED_CONFIG_FLAG_ForceIgnoreMaxMeleeActiveSupportCombatants = 435, // Ignora limite de combatentes corpo a corpo ativos
	CPED_CONFIG_FLAG_StayInDefensiveAreaWhenInVehicle = 436,   // Tenta permanecer na área defensiva definida ao dirigir um veículo
	CPED_CONFIG_FLAG_DontShoutTargetPosition = 437,            // Impede o ped de gritar a posição do alvo para aliados
	CPED_CONFIG_FLAG_DisableHelmetArmor = 438,                 // Aplica dano total de headshot independente do capacete
	CPED_CONFIG_FLAG_CreatedByConcealedPlayer = 439,           // Ped criado por um jogador oculto/invisível
	CPED_CONFIG_FLAG_PermanentlyDisablePotentialToBeWalkedIntoResponse = 440, // Versão permanente e sincronizada de desativar reação a esbarrões
	CPED_CONFIG_FLAG_PreventVehExitDueToInvalidWeapon = 441,   // Impede saída automática do veículo devido a arma inválida (ex: em torres)
	CPED_CONFIG_FLAG_IgnoreNetSessionFriendlyFireCheckForAllowDamage = 442, // Ignora configuração de fogo amigo ao verificar se pode receber dano
	CPED_CONFIG_FLAG_DontLeaveCombatIfTargetPlayerIsAttackedByPolice = 443, // Permanece em combate mesmo que o alvo seja atacado pela polícia
	CPED_CONFIG_FLAG_CheckLockedBeforeWarp = 444,              // Verifica se o veículo está trancado antes de teletransportar para dentro
	CPED_CONFIG_FLAG_DontShuffleInVehicleToMakeRoom = 445,     // Impede mudança de assento para dar lugar a outro jogador
	CPED_CONFIG_FLAG_GiveWeaponOnGetup = 446,                  // Dá uma arma ao ped após ele se levantar
	CPED_CONFIG_FLAG_DontHitVehicleWithProjectiles = 447,      // Projéteis disparados pelo ped ignoram o veículo onde ele está
	CPED_CONFIG_FLAG_DisableForcedEntryForOpenVehiclesFromTryLockedDoor = 448, // Impede entrada forçada em carros abertos a partir de estado de porta trancada
	CPED_CONFIG_FLAG_FiresDummyRockets = 449,                  // Dispara foguetes visuais que não causam dano real
	CPED_CONFIG_FLAG_PedIsArresting = 450,                     // O ped está atualmente realizando uma prisão
	CPED_CONFIG_FLAG_IsDecoyPed = 451,                         // O ped é uma isca que atrai a mira dos inimigos
	CPED_CONFIG_FLAG_HasEstablishedDecoy = 452,                // O ped estabeleceu uma isca
	CPED_CONFIG_FLAG_BlockDispatchedHelicoptersFromLanding = 453, // Impede que helicópteros despachados pousem ou desembarquem peds
	CPED_CONFIG_FLAG_DontCryForHelpOnStun = 454,               // Impede peds de gritarem por ajuda ao serem atingidos por arma de choque
	CPED_CONFIG_FLAG_HitByTranqWeapon = 455,                   // O ped foi atingido por uma arma tranquilizante
	CPED_CONFIG_FLAG_CanBeIncapacitated = 456,                 // O ped pode ser incapacitado
	CPED_CONFIG_FLAG_ForcedAimFromArrest = 457,                // Mira forçada durante prisão
	CPED_CONFIG_FLAG_DontChangeTargetFromMelee = 458,          // Não muda de alvo após um ataque corpo a corpo
	CPED_CONFIG_FLAG_DisableHealthRegenerationWhenStunned = 459, // Desativa regeneração de saúde ao ser atordoado por choque
	CPED_CONFIG_FLAG_RagdollFloatsIndefinitely = 460,          // Impede que o ped morto afunde na água
	CPED_CONFIG_FLAG_BlockElectricWeaponDamage = 461,          // Bloqueia dano de armas elétricas
	_0x262A3B8E = 462,                                         // [Flag desconhecida/não documentada na engine atual]
	_0x1AA79A25 = 463                                          // [Flag desconhecida/não documentada na engine atual]
};
}
