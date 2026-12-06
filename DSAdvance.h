#pragma once

// C++ Standard Library
#include <algorithm>      // For std::transform & std::clamp
#include <cmath>          // For math: powf, sqrtf, roundf и т.д.
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>  // For std::unordered_map (KeyNameToKeyCode)
#include <vector>

// Windows & External Libraries
#include <windows.h>
#include "IniReader/IniReader.h"

#pragma warning(push)
//#pragma warning(disable: 4190) // Warning C4190
#include "JoyShockLibrary/JoyShockLibrary.h"
#pragma warning(pop)

#include "ViGEm/Client.h"
#include "hidapi.h"

// Controllers
#define EMPTY_CONTROLLER				0
#define SONY_DUALSHOCK4					27
#define SONY_DUALSENSE					28
#define NINTENDO_JOYCONS				29

#define SONY_VENDOR						0x054C
#define SONY_DS4_USB					0x05C4
#define SONY_DS4_V2_USB					0x09CC
#define SONY_DS4_DONGLE					0x0BA0
#define SONY_DS4_BT						0x081F // ?
#define SONY_DS5						0x0CE6
#define SONY_DS5_EDGE					0x0DF2

// DS4 compatible controllers
#define BROOK_DS4_VENDOR				0x0C12
#define BROOK_DS4_USB					0x0E20

#define NINTENDO_VENDOR					0x57E
#define NINTENDO_SWITCH_PRO				0x2009
#define NINTENDO_JOYCON_L				0x2006
#define NINTENDO_JOYCON_R				0x2007

#define DS_STATUS_BATTERY_CAPACITY		0xF
#define DS_STATUS_CHARGING				0xF0
#define DS_STATUS_CHARGING_SHIFT		4
#define DS_BATTERY_MAX					8
#define DS4_USB_BATTERY_MAX				11

// Xbox
#define XINPUT_GAMEPAD_DPAD_UP          0x0001
#define XINPUT_GAMEPAD_DPAD_DOWN        0x0002
#define XINPUT_GAMEPAD_DPAD_LEFT        0x0004
#define XINPUT_GAMEPAD_DPAD_RIGHT       0x0008
#define XINPUT_GAMEPAD_GUIDE            0x0400
#define XINPUT_GAMEPAD_START            0x0010
#define XINPUT_GAMEPAD_BACK             0x0020
#define XINPUT_GAMEPAD_LEFT_THUMB       0x0040
#define XINPUT_GAMEPAD_RIGHT_THUMB      0x0080
#define XINPUT_GAMEPAD_LEFT_SHOULDER    0x0100
#define XINPUT_GAMEPAD_RIGHT_SHOULDER   0x0200
#define XINPUT_GAMEPAD_A                0x1000
#define XINPUT_GAMEPAD_B                0x2000
#define XINPUT_GAMEPAD_X                0x4000
#define XINPUT_GAMEPAD_Y				0x8000

// Custom consts
#define XINPUT_GAMEPAD_LEFT_TRIGGER     0x10000
#define XINPUT_GAMEPAD_RIGHT_TRIGGER    0x20000
#define XINPUT_GAMEPAD_LEFT_STICK_UP     0x40000
#define XINPUT_GAMEPAD_LEFT_STICK_DOWN   0x80000
#define XINPUT_GAMEPAD_LEFT_STICK_LEFT   0x100000
#define XINPUT_GAMEPAD_LEFT_STICK_RIGHT  0x200000
#define XINPUT_GAMEPAD_RIGHT_STICK_UP    0x400000
#define XINPUT_GAMEPAD_RIGHT_STICK_DOWN  0x800000
#define XINPUT_GAMEPAD_RIGHT_STICK_LEFT  0x1000000
#define XINPUT_GAMEPAD_RIGHT_STICK_RIGHT 0x2000000

#define XINPUT_GAMEPAD_EMPTY            0xFFFFFFFF //@134 Fake button, no input
#define KBM_MUTE                        0xFFFF // Маркер тишины для LongPress KBM

// Modes
#define EmuGamepadDisabled				2
#define EmuGamepadEnabled				0
#define EmuGamepadOnlyDriving			1
#define EmuKeyboardAndMouse				3
#define EmuGamepadMaxModes				3

#define AimMouseMode					true
#define AimJoystickMode					false

#define GamepadDefaultMode				0
#define MotionDrivingMode				1
#define MotionAimingMode				2
#define MotionAimingModeOnlyPressed		3
#define TouchpadSticksMode				4
#define DesktopMode						5

#define ExPedalsAlwaysRacing			0
#define ExPedalsDependentMode			1

#define LeftStickDefaultMode			0
#define LeftStickPressOnceMode			1
#define LeftStickAutoPressMode			2
#define LeftStickMuteMode				3	//@145
#define LeftStickMaxModes				3

#define ScreenShotCustomKeyMode			0
#define ScreenShotXboxGameBarMode		1
#define ScreenShotSteamMode				2
#define ScreenShotMultiMode				3
#define ScreenShotMaxModes				3

//#define	SkipPollTimeOut					15
//#define	PSReleasedTimeOut				30
#define SkipPollTimeOutMS				225  // 15 ticks * 15 ms
#define PSReleasedTimeOutMS				450  // 30 ticks * 15 ms
#define ButtonReleasedTimeOutMS			300  // 20 ticks * 15 ms

#define WASDStickMode					1
#define ArrowsStickMode					2
#define MouseLookStickMode				3
#define MouseWheelStickMode				4
#define NumpadsStickMode				5
#define CustomStickMode					6

#define VK_VOLUME_DOWN2					174 // VK_VOLUME_DOWN - already exists
#define VK_VOLUME_UP2					175
#define VK_VOLUME_MUTE2					173

#define VK_MOUSE_LEFT					501
#define VK_MOUSE_MIDDLE					502
#define VK_MOUSE_RIGHT					503
#define VK_MOUSE_WHEEL_UP				504
#define VK_MOUSE_WHEEL_DOWN				505


#define VK_NUMPAD_ENTER					522
#define VK_TASK_MANAGER					523 // Ctrl + Shift + Esc
#define VK_NEW_TAB						524 // Ctrl + T
#define VK_CLOSE_TAB					525 // Ctrl + W
#define VK_REOPEN_TAB					526 // Ctrl + Shift + T
#define VK_UNDO							527 // Ctrl + Z
#define VK_ALT_TAB						528 // Alt + Tab
#define VK_START_MENU					521
#define VK_HIDE_APPS					506
#define VK_SWITCH_APP					507
#define VK_CLOSE_APP					508
#define VK_DISPLAY_KEYBOARD				509
#define VK_GAMEBAR						510
#define VK_GAMEBAR_SCREENSHOT			511
#define VK_GAMEBAR_RECORD				512
#define VK_STEAM_SCREENSHOT				513
#define VK_MULTI_SCREENSHOT				514
#define VK_FULLSCREEN					515
//#define VK_FULLSCREEN_PLUS			516
#define VK_CHANGE_LANGUAGE				517
#define VK_CUT							518
#define VK_COPY							519
#define VK_PASTE						520
#define VK_RUN_CUSTOM_EXE				532 // Запуск пользовательского приложения / скрипта
#define VK_KILL_CUSTOM_EXE				533 // Завершение процесса кастомного приложения
#define VK_JC_KEYBOARD					534 // Запуск нативной клавиатуры Keyboard.exe

#define TOUCHPAD_LEFT_AREA				0.33
#define TOUCHPAD_RIGHT_AREA				0.67

//@115 Функция расчета линейности стика (Response Curve)
inline float ApplyLinearity(float value, float linearity) {
	if (linearity == 50.0f || value == 0.0f) {
		return value; // Быстрый обход для дефолтного (линейного) значения
	}
	// Рассчитываем степень p (теперь при 0 степень = 4.0, при 100 степень = 0.25)
	float p = powf(2.0f, (50.0f - linearity) / 25.0f);
	return (value >= 0.0f ? 1.0f : -1.0f) * powf(fabsf(value), p);
}

//@133 Ускоренная функция расчета линейности стика (степень p рассчитывается заранее)
inline float ApplyLinearityFast(float value, float p_precalculated) {
	if (p_precalculated == 1.0f || value == 0.0f) {
		return value; // Быстрый обход для 1:1 линейности
	}
	return (value >= 0.0f ? 1.0f : -1.0f) * powf(fabsf(value), p_precalculated);
}

// Aiming
//#define FrameTime						0.0166666666666667f // 1.f / 60.f
//#define Tightening						2.f	//@117 in config

// Mic LED status
#define MIC_LED_ON						0x01
#define MIC_LED_PULSE					0x02
#define MIC_LED_OFF						0x00

#define ADAPTIVE_TRIGGERS_MODE_MAX			9
#define ADAPTIVE_TRIGGERS_DEPENDENT_MODE_1	1
#define ADAPTIVE_TRIGGERS_DEPENDENT_MODE_2	2
#define ADAPTIVE_TRIGGERS_DEPENDENT_MODE_3	3

#define ADAPTIVE_TRIGGERS_RUMBLE_MODE		1
#define ADAPTIVE_TRIGGERS_PISTOL_MODE		2
#define ADAPTIVE_TRIGGERS_AUTOMATIC_MODE	3
#define ADAPTIVE_TRIGGERS_RIFLE_MODE		4
#define ADAPTIVE_TRIGGERS_BOW_MODE			5
#define ADAPTIVE_TRIGGERS_CAR_MODE			6

inline bool ExternalPedalsConnected = false;
inline HANDLE hSerial;
inline std::thread *pArduinoReadThread = NULL;
inline float PedalsValues[2];

//inline std::vector<std::string> KMProfiles;
//inline int KMProfileIndex = 0;
//inline int KMGameProfileIndex = 0;
inline std::vector<std::string> XboxProfiles;
inline int XboxProfileIndex = 0;

enum JoystickAxis {	//@114 рабочие dinput педали
	AXIS_X,
	AXIS_Y,
	AXIS_Z,
	AXIS_R, // Z-Rotation / Rudder
	AXIS_U, // X-Rotation / Slider 1
	AXIS_V  // Y-Rotation / Slider 2 / Dial
};

// Функция парсинга имени оси из Config.ini в Enum при запуске программы
inline JoystickAxis ParseAxisName(const std::string& name) {
	std::string upper = name;
	for (auto &c : upper) c = toupper(c);
	if (upper == "X") return AXIS_X;
	if (upper == "Y") return AXIS_Y;
	if (upper == "Z") return AXIS_Z;
	if (upper == "R" || upper == "Z-ROTATION" || upper == "ZROT" || upper == "RUDDER") return AXIS_R;
	if (upper == "U" || upper == "X-ROTATION" || upper == "XROT" || upper == "SLIDER1") return AXIS_U;
	if (upper == "V" || upper == "Y-ROTATION" || upper == "YROT" || upper == "SLIDER2" || upper == "DIAL") return AXIS_V;
	return AXIS_V; // фолбэк по умолчанию
}

// Быстрый геттер значения оси по Enum внутри 250 Гц цикла
inline DWORD GetAxisValue(const JOYINFOEX& info, JoystickAxis axis) {
	switch (axis) {
	case AXIS_X: return info.dwXpos;
	case AXIS_Y: return info.dwYpos;
	case AXIS_Z: return info.dwZpos;
	case AXIS_R: return info.dwRpos;
	case AXIS_U: return info.dwUpos;
	case AXIS_V: return info.dwVpos;
	default:     return info.dwVpos;
	}
}

struct InputOutState {
	unsigned char LEDRed;
	unsigned char LEDGreen;
	unsigned char LEDBlue;
	unsigned int LEDColor;
	unsigned char LEDBrightness;
	unsigned char LargeMotor;
	unsigned char SmallMotor;
	unsigned char PlayersCount = 0;
	unsigned char MicLED;
};

struct Button {	//Update for //@143
	//bool PressedOnce = false;
	//bool UnpressedOnce = false;
	int KeyCode = 0;
	int LongKeyCode = 0;
	bool isDown = false;    // Честное состояние: нажата клавиша в ОС или нет
	bool IsPressed = false; // Для совместимости с Motion Wheel
	ULONGLONG nextWheelTime = 0; // Таймер автоповтора для колеса мыши
};

//@134 Выносим трекер сюда, чтобы его видели все функции!
struct SmartButtonTracker {
	int holdTimer = 0;       // Сколько мс кнопка удерживается
	bool longFired = false;  // Сработал ли Long Press
	int tapTimer = 0;        // Таймер виртуального клика при отпускании
	Button longKbmState;     // ДОБАВЛЯЕМ: Свое собственное состояние для Long Press клавиши!
};

struct _ButtonsState {
	Button LeftBumper;
	Button RightBumper;
	Button LeftTrigger;
	Button RightTrigger;
	Button Back;
	Button Start;
	Button Y;
	Button X;
	Button A;
	Button B;
	Button DPADUp;
	Button DPADDown;
	Button DPADLeft;
	Button DPADRight;

	bool DPADAdvancedMode = false;
	Button DPADUpLeft;
	Button DPADUpRight;
	Button DPADDownLeft;
	Button DPADDownRight;

	Button LeftStick;
	Button LeftStickUp;
	Button LeftStickLeft;
	Button LeftStickRight;
	Button LeftStickDown;
	Button RightStick;
	Button RightStickUp;
	Button RightStickLeft;
	Button RightStickRight;
	Button RightStickDown;
	Button PS;
	Button Screenshot;
	Button Record;

	// Multi keys
	Button VolumeUp;
	Button VolumeDown;

	// Keyboard keys
	Button Up;
	Button Down;
	Button Left;
	Button Right;

	// Aditional buttons
	Button JCSL;
	Button JCSR;
	Button ZL;		//@101 additional joy-con buttons for mapping
	Button ZR;
	Button HOME;
	Button CAPTURE;

	Button DSEdgeL4;
	Button DSEdgeR4;

	// Motion wheel
	Button WheelActivationGamepadButton;
	Button WheelDefault;
	Button WheelUp;
	Button WheelDown;
	Button WheelLeft;
	Button WheelRight;

	bool WheelAdvancedMode = false;
	Button WheelUpLeft;
	Button WheelUpRight;
	Button WheelDownLeft;
	Button WheelDownRight;

	Button MeleeGesture; //@119
	Button AutoSprint;	//@126
};

struct AdvancedGamepad {
	hid_device *HidHandle;
	hid_device *HidHandle2;
	std::string DevicePath;
	std::string DevicePath2;
	int DeviceIndex = -1;
	int DeviceIndex2 = -1;
	WORD ControllerType;
	bool USBConnection = false;
	unsigned char BatteryMode;
	unsigned char BatteryLevel;
	unsigned char BatteryLevel2;
	unsigned char LEDBatteryLevel;
	wchar_t *serial_number;
	float AutoPressStickValue = 0;
	unsigned char DefaultLEDBrightness = 0;
	unsigned char RumbleStrength = 100;
	unsigned char PacketCounter = 0;
	unsigned char PacketCounter2 = 0; //@106 Отдельный счетчик для правого джойкона (HidHandle2)
	int RumbleSkipCounter = 300; // Nintendo Pro controller conflict with JoyShockLibrary (waiting after initialization)

	int PSOnlyCheckCount = 0;
	int PSReleasedCount = 0;
	bool PSOnlyPressed = false;

	int ShareOnlyCheckCount = 0;
	bool ShareOnlyPressed = false;
	bool ShareHandled = false;
	bool ShareCheckUnpressed = false;
	//bool ShareIsRecording = false;

	unsigned char LastLEDBrightness = 0; // For battery show
	int GamepadActionMode = 0;
	int LastMotionAIMMode = MotionAimingMode;
	int PrevModeBeforeDriving = GamepadDefaultMode; //@??? Back to exactly MotionAiming mode, after driving mode on/off
	bool TouchSticksOn = false;
	bool SwitchedToDesktopMode = false;

	unsigned int DefaultModeColor;
	unsigned int DrivingModeColor;
	unsigned int AimingModeColor;
	unsigned int AimingModeL2Color;
	unsigned int DesktopModeColor;
	unsigned int TouchSticksModeColor;

	int AdaptiveTriggersOutputMode = 0;
	int AdaptiveTriggersMode = 0;

	JOY_SHOCK_STATE InputState;

	InputOutState OutState;

	struct _Sticks
	{
		float DeadZoneLeftX = 0;
		float DeadZoneLeftY = 0;
		float DeadZoneRightX = 0;
		float DeadZoneRightY = 0;

		bool InvertLeftX = false;
		bool InvertLeftY = false;
		bool InvertRightX = false;
		bool InvertRightY = false;

		float LinearityLeftX = 50.0f;	//@115
		float LinearityLeftY = 50.0f;
		float LinearityRightX = 50.0f;
		float LinearityRightY = 50.0f;

		//@133 Кешированные степени p:
		float p_LeftX = 1.0f;
		float p_LeftY = 1.0f;
		float p_RightX = 1.0f;
		float p_RightY = 1.0f;

		float AntiDeadZoneLeftX = 0.0f;	//@132
		float AntiDeadZoneLeftY = 0.0f;
		float AntiDeadZoneRightX = 0.0f;
		float AntiDeadZoneRightY = 0.0f;

		bool InvertLeftXY = false;		//@118
		bool InvertRightXY = false;

		int MaxLeftStickLimit = 32767; //@138 Ограничитель. По умолчанию стандартный максимум Xbox
		int MaxRightStickLimit = 32767;
	};
	_Sticks Sticks;

	struct _Triggers
	{
		float DeadZoneLeft = 0;
		float DeadZoneRight = 0;
		float AntiDeadZoneLeft = 0.0f;	//@142 
		float AntiDeadZoneRight = 0.0f;
		float LinearityLeft = 50.0f;
		float LinearityRight = 50.0f;
		float p_Left = 1.0f;  // Предрассчитанная степень кривой отклика
		float p_Right = 1.0f;
	};
	_Triggers Triggers;

	struct _KMEmu
	{
		int LeftStickMode = 0;
		int RightStickMode = 0;
		float JoySensX = 0;
		float JoySensY = 0;
		float StickValuePressKey = 0;
		float TriggerValuePressKey = 0;
		float SteeringWheelDeadZone = 0;
		float SteeringWheelReleaseThreshold = 0;
		bool SteeringWheelUseDPAD = false;
		float PrevAxisX = 0.0f;
		float MaxLeftAxisX = 0.0f;
		float MaxRightAxisX = 0.0f;
	};
	_KMEmu KMEmu;

	struct _Motion
	{
		float OffsetAxisX = 0.0f;
		float OffsetAxisY = 0.0f;

		float SensX = 0;
		float SensY = 0;
		float SensAvg = 0;
		float JoySensX = 0;
		float JoySensY = 0;
		float JoySensAvg = 0;
		float SteeringWheelAngle = 0;
		bool AircraftEnabled = false;
		float AircraftPitchAngle = 0;
		int AircraftPitchInverted = 0;
		float AircraftRollSens = 0;
		float CustomMulSens = 1.0f;
		float MouseSmooth = 0.0f;	//@111 EMA Filter
		float JoySmooth = 0.0f;
		float CachedMouseAlpha = 0.0f;	//@133
		float CachedJoyAlpha = 0.0f;
		float EmaGyroX = 0.0f;
		float EmaGyroY = 0.0f;
		float EmaGyroZ = 0.0f;
		float Tightening = 2.0f; //@112 now in config.ini
		bool WasGyroActive = false; //@128 Gyro Activation Delay for MotionAimingMode only
		float RatchetDelayTime = 150.0f;
		int RatchetDelayTimer = 0;
		int RatchetDelayMaxTimer = 0;
		bool GyroApplyLinearity = true;	//@132
		bool GyroApplyAntiDeadZone = false;
		//@137
		float GyroAccelStart = 30.0f; // Порог скорости руки (град/сек), ниже которого разгон спит (1:1)
		float GyroAccelEnd = 300.0f;  // Темп разгона (0.0 = выключено, 1.0 - 2.0 = норма)
		float GyroAccelCap = 2.0f;  // Потолок чувствительности (например, максимум в 2 раза выше)

		float MotionWheelButtonsDeadZone = 0;
		int WheelCounter = 0;
		bool WheelActive = false;
		float WheelAccumX = 0;
		float WheelAccumY = 0;
		int WheelXboxHoldTimer = 0;		//@105 защита от пропуска нажатия Xbox кнопок в Wheel при Sleeptimeout <15
		WORD WheelXboxHoldButton = 0;
		int GestureXTimer = 0;	//@119 Таймеры для Melee
		int GestureXCooldown = 0;

		float PrevAngleRad = 0.0f;	//@121
		float CumulativeOffsetRad = 0.0f;
		bool AngleInitialized = false;

		float PitchPrevAngleRad = 0.0f;
		float PitchCumulativeOffsetRad = 0.0f;
		bool PitchAngleInitialized = false;
		float LinearityWheel = 50.0f;
		bool IsManualCalibrated = false;
		float BaseSensX = 0.0f;
		float BaseSensY = 0.0f;
		float BaseJoySensX = 0.0f;
		float BaseJoySensY = 0.0f;
	};
	_Motion Motion;

	struct _TouchSticks
	{
		float LeftX = 0;
		float LeftY = 0;
		float RightX = 0;
		float RightY = 0;
	};
	_TouchSticks TouchSticks;

	_ButtonsState ButtonsStates;

	struct _SmartButtonTracker { //@134
		int holdTimer = 0;       // Сколько мс кнопка удерживается
		bool longFired = false;  // Сработал ли Long Press
		int tapTimer = 0;        // Таймер виртуального клика при отпускании
	};

	struct _SmartTrackers {
		SmartButtonTracker DPADUp, DPADDown, DPADLeft, DPADRight;
		SmartButtonTracker A, B, X, Y;
		SmartButtonTracker L, R, L3, R3, Back, Start;
		SmartButtonTracker ZL, ZR;
		SmartButtonTracker JCSL, JCSR, HOME, CAPTURE, DSEdgeL4, DSEdgeR4;
	} Trackers;
};
AdvancedGamepad PrimaryGamepad;
AdvancedGamepad SecondaryGamepad;

/*struct SimpleGamepad {
	int deviceID[4];
	hid_device *HidHandle;
	hid_device *HidHandle2;
	std::string DevicePath;
	std::string DevicePath2;
	int DeviceIndex = -1;
	int DeviceIndex2 = -1;
	WORD ControllerType;
	int JSMControllerType;
	bool USBConnection;
	wchar_t *serial_number;
	unsigned char DefaultLEDBrightness = 0;
	unsigned char RumbleOffCounter = 0;
	unsigned int DefaultModeColor;

	JOY_SHOCK_STATE InputState;

	struct _Sticks
	{
		float DeadZoneLeftX = 0;
		float DeadZoneLeftY = 0;
		float DeadZoneRightX = 0;
		float DeadZoneRightY = 0;

		bool InvertLeftX = false;
		bool InvertLeftY = false;
		bool InvertRightX = false;
		bool InvertRightY = false;
	};
	_Sticks Sticks;

	struct _Triggers
	{
		float DeadZoneLeft = 0;
		float DeadZoneRight = 0;
	};
	_Triggers Triggers;

	unsigned char LEDRed;
	unsigned char LEDGreen;
	unsigned char LEDBlue;
	unsigned int LEDColor;
	unsigned char LEDBrightness;
};
SimpleGamepad SecondaryGamepad;*/

struct _AppStatus {
	unsigned short Lang = 0x00; // LANG_NEUTRAL
	int ControllerCount;
	int SkipPollCount = 0;
	bool SecondaryGamepadEnabled = false;
	int GamepadEmulationMode = EmuGamepadEnabled;
	int LastGamepadEmulationMode = EmuGamepadEnabled;
	bool IsDesktopMode = true;
	bool XboxGamepadAttached = true;
	bool AimMode = false;
	int LeftStickMode = 0;
	bool LeftStickPressOnce = false;
	bool ChangeModesWithClick = false;
	bool ChangeModesWithoutAreas = false;
	bool DisableAiming = false;
	bool DisableDriving = false;
	int JoyconChangeModesWithButton = 0;
	bool ShowBatteryStatus = false;
	int BackOutStateCounter = 0;
	bool ShowBatteryStatusOnLightBar = false;
	int ScreenshotMode = 0;
	int ScreenShotKey = VK_GAMEBAR_SCREENSHOT;
	int ExternalPedalsMode = ExPedalsAlwaysRacing;
	int ExternalPedalsXboxModePedal1 = 0;
	bool ExternalPedalsXboxModePedal1Analog = false;
	int ExternalPedalsXboxModePedal2 = 0;
	bool ExternalPedalsXboxModePedal2Analog = false;
	int ExternalPedalsButtons[16] = { 0 };
	DWORD ExternalPedalsValuePress = 0;
	bool ExternalPedalsArduinoConnected = false;
	int ExternalPedalsCOMPort = 0;
	bool ExternalPedalsDInputSearch = false;
	bool ExternalPedalsDInputConnected = false;
	JOYINFOEX ExternalPedalsJoyInfo;
	JOYCAPS ExternalPedalsJoyCaps;
	int ExternalPedalsJoyIndex = JOYSTICKID1;
	JoystickAxis Pedal1Axis = AXIS_V; //@114 Дефолтные оси для безопасности
	JoystickAxis Pedal2Axis = AXIS_U;
	std::string ExternalPedalsDeviceName = "AUTO"; //AUTO - фильтр, или пишем имя руля из joy.cpl в congig
	bool LockedChangeBrightness = false;
	bool LockChangeBrightness = true;
	int BrightnessAreaPressed = 0;
	std::string MicCustomKeyName = "NONE";
	int MicCustomKey = 0;
	std::string SteamScrKeyName = "NONE";
	int SteamScrKey = 0;
	bool BTReset = true;
	bool JoyconRumbleMerge = false;
	int AimingButton = 0;					// Gyro button		//@102
	std::string AimingButtonName;			// в консоль
	int DrivingToggleButton = 0;			// Toggle Hotkey
	std::string DrivingToggleButtonName;	// в консоль
	int AimingToggleButton = 0;				// Toggle Hotkey
	std::string AimingToggleButtonName;		// в консоль
	int AimingModeToggleButton = 0;			// Toggle Hotkey
	std::string AimingModeToggleButtonName;// в консоль
	bool AimingByPressingMode = true;		// switch MotionAimingModeOnlyPressed / MotionAimingMode
	int AimingPressModeToggleButton = 0;	// hotkey для  AimingByPressingMode
	std::string AimingPressModeToggleButtonName;
	bool ShowFullMenu = false;		//@107 Alt+Z change Menu Layers
	bool GyroFromLeft = false;		//@108 Gyro левша Joy-Con
	//int DeviceChangeDebounce = 0;	//@109 Таймер отложенного Refresh, fix connect/reconnect
	ULONGLONG DeviceChangeDeadline = 0;	//@140
	int GyroSpace = 1;				//@113
	std::string LangFile = "";		//@116
	bool SplitJoycons = false;		//@118
	float MeleeGForce = 3.0f;		//@119 Порог перегрузки для Melee жеста в G
	bool EmulateDS4 = false;		//@120 Режим эмуляции DualShock 4 вместо Xbox 360
	bool DS4GyroToSteam = false; //@146 Synthetic DS4 IMU (пайплайн JCAdvance -> DS4_REPORT_EX)
	std::string DrivingCalibrationButtonName = "NONE";	//@121
	int DrivingCalibrationButton = 0;	
	bool StickAsTriggerEnabled = false;		//@122
	std::string RightStickModeButtonName = "NONE";
	int RightStickModeButton = 0;
	bool AutoCalibrationEnabled = true; // @124
	bool IsManualCalibrating = false;
	//int ManualCalibrationTimer = 0;
	ULONGLONG ManualCalibDeadline = 0;	//@140
	int GyroCalibrateButton = 0;	//@124 gamepad calib
	std::string GyroCalibrateButtonName;
	bool StartupCalibrationFrozen = false;
	int CalibRumbleTimer = 0;
	bool BackgroundCalibSound = false;
	bool IsOsdActive = false;	//@130
	int OsdType = 0; //@139 0 = AHK Desktop, 1 = RTSS Direct
	int OsdPosX = 20;
	int OsdPosY = 20;
	int LastControllersSignature = 0; //@135 Контрольная сумма реально подключенных геймпадов
	int LongPressTimeOut = 300;	//@134
	unsigned int JustPressedButtons = 0; // @136 Кнопки, нажатые СТРОГО в текущем кадре
	unsigned int PrevGamepadButtons = 0; // Кнопки прошлого кадра

	struct _HotKeys
	{
		std::string ResetKeyName;
		int ResetKey = 0;
		int OSDKey = 0;	//@130
		std::string GyroCalibrateKeyName = "NONE"; // @124 keyboard calib
		int GyroCalibrateKey = 0;
		std::string AccelCalibrateKeyName = "NONE";		//@131
		int AccelCalibrateKey = 0;
	};
	_HotKeys HotKeys;
	bool DeadZoneMode = false;

	unsigned int BatteryFineColor = 65280; // WebColorToRGB("00ff00"); // Green
	unsigned int BatteryWarningColor = 16776960; // WebColorToRGB("ffff00"); // Yellow 
	unsigned int BatteryCriticalColor = 16711680; // WebColorToRGB("ff0000"); // RedPrimaryGamepad.RumbleOffCounter

	bool XboxGamepadReset = false;
	int SleepTimeOut = 15;
	int SkipPollTimeOut = 15;
	int PSReleasedTimeOut = 30;
	int ButtonCheckTimeOut = 20;
	float FrameTime = 0.0166666666666667f;
}; _AppStatus AppStatus;

//struct _Settings {}; _Settings Settings;

struct EulerAngles {
	double Yaw;
	double Pitch;
	double Roll;
};

struct TouchpadTouch {
	bool Touched;
	float InitAxisX, InitAxisY;
	float AxisX, AxisY;
	float LastAxisX = 0, LastAxisY = 0;
};

struct _CurrentXboxProfile {
	unsigned int LeftBumper = XINPUT_GAMEPAD_LEFT_SHOULDER;
	unsigned int RightBumper = XINPUT_GAMEPAD_RIGHT_SHOULDER;
	//unsigned int LeftTrigger = ;
	//unsigned int RightTrigger = ;
	unsigned Back = XINPUT_GAMEPAD_BACK;
	unsigned Start = XINPUT_GAMEPAD_START;
	unsigned int DPADUp = XINPUT_GAMEPAD_DPAD_UP;
	unsigned int DPADDown = XINPUT_GAMEPAD_DPAD_DOWN;
	unsigned int DPADLeft = XINPUT_GAMEPAD_DPAD_LEFT;
	unsigned int DPADRight = XINPUT_GAMEPAD_DPAD_RIGHT;
	unsigned int Y = XINPUT_GAMEPAD_Y;
	unsigned int X = XINPUT_GAMEPAD_X;
	unsigned int A = XINPUT_GAMEPAD_A;
	unsigned int B = XINPUT_GAMEPAD_B;
	unsigned int LeftStick = XINPUT_GAMEPAD_LEFT_THUMB;
	unsigned int RightStick = XINPUT_GAMEPAD_RIGHT_THUMB;
	bool SwapSticksAxis = true;
	bool SwapTriggers = true;

	unsigned int AutoSprintButton = 0;	//@126

	int RightStickMode = 0; //@123 Stick as button: 0 = Default, 1 = Triggers, 2 = Buttons
	unsigned int RightStickUp = 0;
	unsigned int RightStickDown = 0;
	unsigned int RightStickLeft = 0;
	unsigned int RightStickRight = 0;
	std::vector<int> RightStickCycleModes = { 0, 1, 2 }; // Допустимые режимы для хоткея (можно менять в профиле например = 0,2)
	int RightStickCycleIndex = 0;                        // Текущий шаг в списке

	std::string RunExePath = ""; //@143 Путь к кастомному приложению из [SETTINGS] RunExe
	std::string KillExeName = ""; // Имя процесса для аварийного завершения из [SETTINGS] KillExe

	// Motion wheel
	int WheelActivationButton = 0;
	unsigned int WheelDefault = 0;
	unsigned int WheelUp = 0;
	unsigned int WheelDown = 0;
	unsigned int WheelLeft = 0;
	unsigned int WheelRight = 0;

	bool WheelAdvancedMode = false;
	unsigned int WheelUpLeft = 0;
	unsigned int WheelUpRight = 0;
	unsigned int WheelDownLeft = 0;
	unsigned int WheelDownRight = 0;

	unsigned int MeleeGesture = 0; //@119

	unsigned int JCSL = 0;
	unsigned int JCSR = 0;

	unsigned int DSEdgeL4 = 0;
	unsigned int DSEdgeR4 = 0;
	unsigned int ZL = 0;
	unsigned int ZR = 0;
	unsigned int HOME = 0;		//@101 additional joy-con buttons for mapping
	unsigned int CAPTURE = 0;

	unsigned int DPADUpLong = 0;	//@134 Smart Actions for Short/Long Press buttons
	unsigned int DPADDownLong = 0;
	unsigned int DPADLeftLong = 0;
	unsigned int DPADRightLong = 0;
	unsigned int ALong = 0;
	unsigned int BLong = 0;
	unsigned int XLong = 0;
	unsigned int YLong = 0;
	unsigned int LeftBumperLong = 0;
	unsigned int RightBumperLong = 0;
	unsigned int LeftStickLong = 0;
	unsigned int RightStickLong = 0;
	unsigned int BackLong = 0;
	unsigned int StartLong = 0;
	unsigned int JCSLLong = 0;
	unsigned int JCSRLong = 0;
	unsigned int HOMELong = 0;
	unsigned int CAPTURELong = 0;
	unsigned int DSEdgeL4Long = 0;
	unsigned int DSEdgeR4Long = 0;
};
_CurrentXboxProfile CurrentXboxProfile;

/*void MousePress(int MouseBtn, bool ButtonPressed, Button* ButtonState) {
	if (ButtonPressed) {
		ButtonState->UnpressedOnce = true;
		if (ButtonState->PressedOnce == false) {
			if (MouseBtn == VK_MOUSE_LEFT)
				mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
			else if (MouseBtn == VK_MOUSE_RIGHT)
				mouse_event(MOUSEEVENTF_RIGHTDOWN, 0, 0, 0, 0);
			else if (MouseBtn == VK_MOUSE_MIDDLE)
				mouse_event(MOUSEEVENTF_MIDDLEDOWN, 0, 0, 0, 0);
			else if (MouseBtn == VK_MOUSE_WHEEL_UP)
				mouse_event(MOUSEEVENTF_WHEEL, 0, 0, -120, 0);
			else if (MouseBtn == VK_MOUSE_WHEEL_DOWN)
				mouse_event(MOUSEEVENTF_WHEEL, 0, 0, 120, 0);
			ButtonState->PressedOnce = true;
			//printf("pressed\n");
		}
	}
	else if (ButtonPressed == false && ButtonState->UnpressedOnce) {
		//printf("unpressed\n");
		if (MouseBtn == VK_MOUSE_LEFT)
			mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
		else if (MouseBtn == VK_MOUSE_RIGHT)
			mouse_event(MOUSEEVENTF_RIGHTUP, 0, 0, 0, 0);
		else if (MouseBtn == VK_MOUSE_MIDDLE)
			mouse_event(MOUSEEVENTF_MIDDLEUP, 0, 0, 0, 0);
		ButtonState->UnpressedOnce = false;
		ButtonState->PressedOnce = false;
	}
}

void SendKeyScan(WORD scanCode, bool pressed, bool extended = false) {
	INPUT input = { 0 };
	input.type = INPUT_KEYBOARD;
	input.ki.wScan = scanCode;
	input.ki.dwFlags = KEYEVENTF_SCANCODE | (pressed ? 0 : KEYEVENTF_KEYUP);
	if (extended) input.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
	SendInput(1, &input, sizeof(INPUT));
}

// Get scan code via VK / Получить scan-код по VK
WORD VkToScan(WORD vk) {
	return (WORD)MapVirtualKey(vk, MAPVK_VK_TO_VSC);
}*/

//@143 Updated
inline bool IsExtendedKey(WORD vk) {
	switch (vk) {
	case VK_UP:
	case VK_DOWN:
	case VK_LEFT:
	case VK_RIGHT:
	case VK_INSERT:
	case VK_DELETE:
	case VK_HOME:
	case VK_END:
	case VK_PRIOR: // PageUp
	case VK_NEXT:  // PageDown
	case VK_DIVIDE:
	case VK_NUMLOCK:
	case VK_RCONTROL:
	case VK_RMENU:    // Right Alt
	case VK_LWIN:     // Win Left (Критично для Win+D, Win+Tab, Win+Space!)
	case VK_RWIN:     // Win Right
	case VK_APPS:     // Context menu
	case VK_SNAPSHOT: // PrintScreen (Критично для Gamebar скриншота!)
	case VK_VOLUME_MUTE:
	case VK_VOLUME_DOWN:
	case VK_VOLUME_UP:
		return true;
	default:
		return false;
	}
}

/*inline void KeyPress(int KeyCode, bool ButtonPressed, Button* ButtonState, bool SendInputAPI) {
	if (KeyCode == 0) return;
	else if (KeyCode == VK_MOUSE_LEFT || KeyCode == VK_MOUSE_MIDDLE ||
		KeyCode == VK_MOUSE_RIGHT || KeyCode == VK_MOUSE_WHEEL_UP ||
		KeyCode == VK_MOUSE_WHEEL_DOWN) {
		MousePress(KeyCode, ButtonPressed, ButtonState);
	} else if (ButtonPressed) {
		ButtonState->UnpressedOnce = true;
		if (!ButtonState->PressedOnce) {

			auto Press = [&](WORD vk) {
				SendKeyScan(VkToScan(vk), true, IsExtendedKey(vk));
			};

			if (KeyCode < 500) {
				if (SendInputAPI)
					Press(KeyCode);
				else
					keybd_event(KeyCode, MapVirtualKey(KeyCode, MAPVK_VK_TO_VSC), 0, 0);
			}
			else if (KeyCode == VK_NUMPAD_ENTER) {
				if (SendInputAPI)
					SendKeyScan(VkToScan(VK_RETURN), true, true);
				else
					keybd_event(VK_RETURN, 0x45, KEYEVENTF_EXTENDEDKEY | 0, 0);
			} else if (KeyCode == VK_START_MENU) {
				keybd_event(VK_LWIN, 0x45, 0, 0);

			} else if (KeyCode == VK_HIDE_APPS) {
				keybd_event(VK_LWIN, 0x45, 0, 0);
				keybd_event('D', 0x45, 0, 0);

			} else if (KeyCode == VK_SWITCH_APP) {
				keybd_event(VK_LWIN, 0x45, 0, 0);
				keybd_event(VK_TAB, 0x45, 0, 0);

			}
			else if (KeyCode == VK_CLOSE_APP) {
				keybd_event(VK_LMENU, 0x45, 0, 0);
				keybd_event(VK_F4, 0x45, 0, 0);

			} else if (KeyCode == VK_DISPLAY_KEYBOARD) {
				keybd_event(VK_LWIN, 0x45, 0, 0);
				keybd_event(VK_CONTROL, 0x45, 0, 0);
				keybd_event('O', 0x45, 0, 0);

			} else if (KeyCode == VK_GAMEBAR) {
				keybd_event(VK_LWIN, 0x45, 0, 0);
				keybd_event('G', 0x45, 0, 0);

			} else if (KeyCode == VK_GAMEBAR_SCREENSHOT || KeyCode == VK_MULTI_SCREENSHOT) {
				keybd_event(VK_LWIN, 0x45, 0, 0);
				keybd_event(VK_LMENU, 0x45, 0, 0);
				keybd_event(VK_SNAPSHOT, 0x45, 0, 0);

			} else if (KeyCode == VK_GAMEBAR_RECORD) {
				keybd_event(VK_LWIN, 0x45, 0, 0);
				keybd_event(VK_LMENU, 0x45, 0, 0);
				keybd_event('R', 0x45, 0, 0);

			} else if (KeyCode == VK_STEAM_SCREENSHOT) {
					keybd_event(AppStatus.SteamScrKey, 0x45, 0, 0);

			} else if (KeyCode == VK_FULLSCREEN || KeyCode == VK_FULLSCREEN_PLUS) {
				keybd_event(VK_LMENU, 0x45, 0, 0);
				keybd_event(VK_RETURN, 0x45, 0, 0);

			} else if (KeyCode == VK_CHANGE_LANGUAGE) {
				keybd_event(VK_LMENU, 0x45, 0, 0);
				keybd_event(VK_LSHIFT, 0x45, 0, 0);

			} else if (KeyCode == VK_CUT) {
				keybd_event(VK_LCONTROL, 0x45, 0, 0);
				keybd_event('X', 0x45, 0, 0);
			
			} else if (KeyCode == VK_COPY) {
				keybd_event(VK_LCONTROL, 0x45, 0, 0);
				keybd_event('C', 0x45, 0, 0);
			
			} else if (KeyCode == VK_PASTE) {
				keybd_event(VK_LCONTROL, 0x45, 0, 0);
				keybd_event('V', 0x45, 0, 0);
			}

			ButtonState->PressedOnce = true;
			//printf("pressed\n");
		}
	}
	else if (!ButtonPressed && ButtonState->UnpressedOnce) {

		auto Release = [&](WORD vk) {
			SendKeyScan(VkToScan(vk), false, IsExtendedKey(vk));
		};

		if (KeyCode < 500) {
			if (SendInputAPI)
				Release(KeyCode);
			else
				keybd_event(KeyCode, MapVirtualKey(KeyCode, MAPVK_VK_TO_VSC), KEYEVENTF_KEYUP, 0);
		
		}
		else if (KeyCode == VK_NUMPAD_ENTER) {
			if (SendInputAPI)
				SendKeyScan(VkToScan(VK_RETURN), false, true);
			else
				keybd_event(VK_RETURN, 0x45, KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP, 0);

		} else if (KeyCode == VK_START_MENU) {
			keybd_event(VK_LWIN, 0x45, KEYEVENTF_KEYUP, 0);

		} else if (KeyCode == VK_HIDE_APPS) {
			keybd_event('D', 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LWIN, 0x45, KEYEVENTF_KEYUP, 0);

		} else if (KeyCode == VK_SWITCH_APP) {
			keybd_event(VK_TAB, 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LWIN, 0x45, KEYEVENTF_KEYUP, 0);

		}
		else if (KeyCode == VK_CLOSE_APP) {
			keybd_event(VK_F4, 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LMENU, 0x45, KEYEVENTF_KEYUP, 0);

		} else if (KeyCode == VK_DISPLAY_KEYBOARD) {
			keybd_event('O', 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_CONTROL, 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LWIN, 0x45, KEYEVENTF_KEYUP, 0);

		} else if (KeyCode == VK_GAMEBAR) {
			keybd_event('G', 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LWIN, 0x45, KEYEVENTF_KEYUP, 0);

		} else if (KeyCode == VK_GAMEBAR_SCREENSHOT || (KeyCode == VK_MULTI_SCREENSHOT)) {
			keybd_event(VK_SNAPSHOT, 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LMENU, 0x45,KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LWIN, 0x45, KEYEVENTF_KEYUP, 0);
			if (KeyCode == VK_MULTI_SCREENSHOT) { keybd_event(AppStatus.SteamScrKey, 0x45, 0, 0);  keybd_event(AppStatus.SteamScrKey, 0x45, KEYEVENTF_KEYUP, 0); } // Steam

		} else if (KeyCode == VK_GAMEBAR_RECORD) {
			keybd_event('R', 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LMENU, 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LWIN, 0x45, KEYEVENTF_KEYUP, 0);

		}
		else if (KeyCode == VK_STEAM_SCREENSHOT) {
			keybd_event(AppStatus.SteamScrKey, 0x45, KEYEVENTF_KEYUP, 0);

		} else if (KeyCode == VK_FULLSCREEN || KeyCode == VK_FULLSCREEN_PLUS) {
			keybd_event(VK_RETURN, 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LMENU, 0x45, KEYEVENTF_KEYUP, 0);
			if (KeyCode == VK_FULLSCREEN_PLUS) { keybd_event('F', 0x45,  0, 0);  keybd_event('F', 0x45, KEYEVENTF_KEYUP, 0); } // YouTube / Twitch fullscreen on F

		} else if (KeyCode == VK_CHANGE_LANGUAGE) {
			keybd_event(VK_LSHIFT, 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LMENU, 0x45, KEYEVENTF_KEYUP, 0);

		} else if (KeyCode == VK_CUT) {
			keybd_event('X', 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LCONTROL, 0x45, KEYEVENTF_KEYUP, 0);
		
		} else if (KeyCode == VK_COPY) {
			keybd_event('C', 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LCONTROL, 0x45, KEYEVENTF_KEYUP, 0);
		
		} else if (KeyCode == VK_PASTE) {
			keybd_event('V', 0x45, KEYEVENTF_KEYUP, 0);
			keybd_event(VK_LCONTROL, 0x45, KEYEVENTF_KEYUP, 0);
		}

		ButtonState->UnpressedOnce = false;
		ButtonState->PressedOnce = false;
	}
}*/

//@143 New KBM
/*inline void MousePress(int MouseBtn, bool ButtonPressed, Button* ButtonState) {
	if (ButtonPressed == ButtonState->isDown) return;
	ButtonState->isDown = ButtonPressed;

	DWORD flag = 0;
	if (MouseBtn == VK_MOUSE_LEFT)        flag = ButtonPressed ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_LEFTUP;
	else if (MouseBtn == VK_MOUSE_RIGHT)  flag = ButtonPressed ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_RIGHTUP;
	else if (MouseBtn == VK_MOUSE_MIDDLE) flag = ButtonPressed ? MOUSEEVENTF_MIDDLEDOWN : MOUSEEVENTF_MIDDLEUP;
	else if (ButtonPressed) {
		if (MouseBtn == VK_MOUSE_WHEEL_UP)   mouse_event(MOUSEEVENTF_WHEEL, 0, 0, 120, 0);
		else if (MouseBtn == VK_MOUSE_WHEEL_DOWN) mouse_event(MOUSEEVENTF_WHEEL, 0, 0, -120, 0);
		ButtonState->isDown = false; // Колесо мыши — импульсное событие
		return;
	}

	if (flag) mouse_event(flag, 0, 0, 0, 0);
}*/

//@143 New KBM
inline void MousePress(int MouseBtn, bool ButtonPressed, Button* ButtonState) {
	if (MouseBtn == VK_MOUSE_WHEEL_UP || MouseBtn == VK_MOUSE_WHEEL_DOWN) {
		DWORD delta = (MouseBtn == VK_MOUSE_WHEEL_UP) ? 120 : static_cast<DWORD>(-120);
		if (ButtonPressed) {
			ULONGLONG now = GetTickCount64();
			if (!ButtonState->isDown) {
				// 1-й шаг: мгновенный отклик + пауза 280 мс перед автоповтором
				mouse_event(MOUSEEVENTF_WHEEL, 0, 0, delta, 0);
				ButtonState->isDown = true;
				ButtonState->nextWheelTime = now + 280;
			}
			else if (now >= ButtonState->nextWheelTime) {
				// Плавный автоповтор при удержании: каждые 85 мс (~12 шагов/сек)
				mouse_event(MOUSEEVENTF_WHEEL, 0, 0, delta, 0);
				ButtonState->nextWheelTime = now + 85;
			}
		}
		else {
			ButtonState->isDown = false;
			ButtonState->nextWheelTime = 0;
		}
		return;
	}

	if (ButtonPressed == ButtonState->isDown) return;
	ButtonState->isDown = ButtonPressed;

	DWORD flag = 0;
	if (MouseBtn == VK_MOUSE_LEFT)        flag = ButtonPressed ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_LEFTUP;
	else if (MouseBtn == VK_MOUSE_RIGHT)  flag = ButtonPressed ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_RIGHTUP;
	else if (MouseBtn == VK_MOUSE_MIDDLE) flag = ButtonPressed ? MOUSEEVENTF_MIDDLEDOWN : MOUSEEVENTF_MIDDLEUP;

	if (flag) mouse_event(flag, 0, 0, 0, 0);
}

inline void KeyPress(int KeyCode, bool ButtonPressed, Button* ButtonState) {
	if (KeyCode == 0 || KeyCode == KBM_MUTE || !ButtonState) return;
	if (KeyCode >= VK_MOUSE_LEFT && KeyCode <= VK_MOUSE_WHEEL_DOWN) {
		MousePress(KeyCode, ButtonPressed, ButtonState);
		return;
	}

	if (ButtonPressed == ButtonState->isDown) return;
	ButtonState->isDown = ButtonPressed;

	// 1. ИГРОВОЙ КОНТУР: Обычные клавиши (WASD, Enter, цифры, пробел, медиа)
	// Работает через низкоуровневый SendInput со сканкодами — максимальный отклик в играх
	auto MakeGameKey = [](WORD vk, bool down) -> INPUT {
		INPUT in = { 0 };
		in.type = INPUT_KEYBOARD;
		WORD scan = (WORD)MapVirtualKey(vk, MAPVK_VK_TO_VSC);

		if (scan != 0) {
			in.ki.wScan = scan;
			in.ki.dwFlags = KEYEVENTF_SCANCODE; // Аппаратный сканкод для 3D-движков
		}
		else {
			in.ki.wVk = vk; // Для кнопок громкости и мультимедиа
		}

		if (!down) in.ki.dwFlags |= KEYEVENTF_KEYUP;
		if (IsExtendedKey(vk)) in.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
		return in;
	};

	if (KeyCode < 500 || KeyCode == VK_NUMPAD_ENTER) {
		WORD vk = (KeyCode == VK_NUMPAD_ENTER) ? VK_RETURN : (WORD)KeyCode;
		INPUT in = MakeGameKey(vk, ButtonPressed);
		SendInput(1, &in, sizeof(INPUT));
		return;
	}

	// 2. СИСТЕМНЫЙ КОНТУР: Универсальный хелпер комбо-макросов (Ctrl, Alt, Shift, Win + буквы)
	// МЕХАНИКА РАБОТЫ ХЕЛПЕРА:
	// - Использует системный keybd_event с фиктивным сканкодом 0x45 (наследие r57zone).
	//   Это заставляет Windows интерпретировать комбинацию на уровне глобального состояния клавиатуры, например
	//   полностью блокируя драйвер русской раскладки (kbdru.dll) от подмены сочетаний на буквы "я, ч, с, м".
	// - При зажатии кнопки (pressed=true): последовательно нажимает клавиши от модификаторов к целевой букве.
	// - При отпускании кнопки (pressed=false): автоматически отпускает клавиши в строго обратном порядке,
	//   что полностью исключает залипание модификаторов (Ctrl, Alt, Shift, Win) в Windows.
	// - Обход списка выполнен через константные указатели без аллокаций памяти (Zero Allocation / 0 байт RAM).
	auto SendMacroCombo = [](bool pressed, std::initializer_list<WORD> keys) {
		if (pressed) {
			for (WORD vk : keys) {
				DWORD flags = IsExtendedKey(vk) ? KEYEVENTF_EXTENDEDKEY : 0;
				keybd_event((BYTE)vk, 0x45, flags, 0);
			}
		}
		else {
			for (const WORD* it = keys.end(); it != keys.begin(); ) {
				--it;
				DWORD flags = KEYEVENTF_KEYUP | (IsExtendedKey(*it) ? KEYEVENTF_EXTENDEDKEY : 0);
				keybd_event((BYTE)*it, 0x45, flags, 0);
			}
		}
	};

	switch (KeyCode) {
		// Буфер обмена (Работает на любом языке мира: русском, английском и др.)
	case VK_COPY:           SendMacroCombo(ButtonPressed, { VK_LCONTROL, 'C' }); break;
	case VK_PASTE:          SendMacroCombo(ButtonPressed, { VK_LCONTROL, 'V' }); break;
	case VK_CUT:            SendMacroCombo(ButtonPressed, { VK_LCONTROL, 'X' }); break;
	case VK_UNDO:           SendMacroCombo(ButtonPressed, { VK_LCONTROL, 'Z' }); break;

		// Вкладки браузера
	case VK_NEW_TAB:        SendMacroCombo(ButtonPressed, { VK_LCONTROL, 'T' }); break;
	case VK_CLOSE_TAB:      SendMacroCombo(ButtonPressed, { VK_LCONTROL, 'W' }); break;
	case VK_REOPEN_TAB:     SendMacroCombo(ButtonPressed, { VK_LCONTROL, VK_LSHIFT, 'T' }); break;

		// Управление окнами и системой
	case VK_TASK_MANAGER:   SendMacroCombo(ButtonPressed, { VK_LCONTROL, VK_LSHIFT, VK_ESCAPE }); break;
	case VK_CLOSE_APP:      SendMacroCombo(ButtonPressed, { VK_LMENU, VK_F4 }); break;
	case VK_HIDE_APPS:      SendMacroCombo(ButtonPressed, { VK_LWIN, 'D' }); break;
	case VK_SWITCH_APP:     SendMacroCombo(ButtonPressed, { VK_LWIN, VK_TAB }); break;
	case VK_ALT_TAB:        SendMacroCombo(ButtonPressed, { VK_LMENU, VK_TAB }); break;
	case VK_START_MENU:     SendMacroCombo(ButtonPressed, { VK_LWIN }); break;
	case VK_FULLSCREEN:     SendMacroCombo(ButtonPressed, { VK_LMENU, VK_RETURN }); break;
	case VK_CHANGE_LANGUAGE:SendMacroCombo(ButtonPressed, { VK_LWIN, VK_SPACE }); break;
	case VK_DISPLAY_KEYBOARD:SendMacroCombo(ButtonPressed, { VK_LWIN, VK_LCONTROL, 'O' }); break;

		// Скриншоты и Gamebar
	case VK_GAMEBAR:        SendMacroCombo(ButtonPressed, { VK_LWIN, 'G' }); break;
	case VK_GAMEBAR_SCREENSHOT: SendMacroCombo(ButtonPressed, { VK_LWIN, VK_LMENU, VK_SNAPSHOT }); break;
	case VK_GAMEBAR_RECORD: SendMacroCombo(ButtonPressed, { VK_LWIN, VK_LMENU, 'R' }); break;
	case VK_STEAM_SCREENSHOT:
	{
		WORD scrKey = (AppStatus.SteamScrKey != 0) ? (WORD)AppStatus.SteamScrKey : VK_F12;
		SendMacroCombo(ButtonPressed, { scrKey });
	}
	break;

	// Кастомные приложения и нативная клавиатура JCAdvance
	case VK_RUN_CUSTOM_EXE:
		if (ButtonPressed && !CurrentXboxProfile.RunExePath.empty()) {
			ShellExecuteA(NULL, "open", CurrentXboxProfile.RunExePath.c_str(), NULL, NULL, SW_SHOWNORMAL);
		}
		break;
	case VK_KILL_CUSTOM_EXE:
		if (ButtonPressed && !CurrentXboxProfile.KillExeName.empty()) {
			std::string exeName = CurrentXboxProfile.KillExeName;
			size_t slashPos = exeName.find_last_of("\\/");
			if (slashPos != std::string::npos) exeName = exeName.substr(slashPos + 1);

			std::thread([exeName]() {
				std::string killCmd = "taskkill /IM \"" + exeName + "\" /F > nul 2>&1";
				system(killCmd.c_str());
				Beep(500, 300);
			}).detach();
		}
		break;
	case VK_JC_KEYBOARD:
		if (ButtonPressed) {
			ShellExecuteA(NULL, "open", "Keyboard.exe", NULL, NULL, SW_SHOWNORMAL);
		}
		break;

	default: break;
	}
}

inline bool IsHotkeyTriggered(int gamepadHotkey, WORD kbdMod, WORD kbdKey) {	//@136
	// 1. Проверка клавиатуры напрямую через Windows API
	bool kbdPressed = false;
	if (kbdKey != 0) {
		bool modPressed = (kbdMod == 0) || ((GetAsyncKeyState(kbdMod) & 0x8000) != 0);
		bool keyPressed = ((GetAsyncKeyState(kbdKey) & 0x8000) != 0);

		if (modPressed && keyPressed) {
			if (AppStatus.SkipPollCount == 0) {
				kbdPressed = true;
			}
		}
	}

	// 2. Проверка геймпада (срабатывает строго в момент первого касания!)
	/*bool gamepadPressed = false;
	if (gamepadHotkey != 0 && AppStatus.JoyconChangeModesWithButton == 0) {
		// Все кнопки хоткея должны быть зажаты:
		if ((PrimaryGamepad.InputState.buttons & gamepadHotkey) == (unsigned int)gamepadHotkey) {
			// Хотя бы одна кнопка хоткея должна быть нажата ИМЕННО В ЭТОМ КАДРЕ (фронт сигнала):
			if ((AppStatus.JustPressedButtons & gamepadHotkey) != 0) {
				// Защита комбо: если это одиночные CAPTURE, HOME или PS —
				// проверяем, что НЕ зажаты другие кнопки (X, B, Y, D-Pad и т.д.):
				bool isSingleModifier = (gamepadHotkey == JSMASK_CAPTURE || gamepadHotkey == JSMASK_HOME || gamepadHotkey == JSMASK_PS);
				if (!isSingleModifier || (PrimaryGamepad.InputState.buttons & ~(JSMASK_CAPTURE | JSMASK_HOME | JSMASK_PS)) == 0) {
					gamepadPressed = true;
				}
			}
		}
	}*/

	//@??? 2. Проверка геймпада (с поддержкой AND [+] и OR [/])
	bool gamepadPressed = false;
	if (gamepadHotkey != 0 && AppStatus.JoyconChangeModesWithButton == 0) {
		bool isOrMode = (gamepadHotkey & 0x80000000) != 0;
		unsigned int rawMask = gamepadHotkey & ~0x80000000;

		if (isOrMode) {
			// Режим "ИЛИ" (/): сработает при нажатии ЛЮБОЙ из кнопок именно в этом кадре
			if ((AppStatus.JustPressedButtons & rawMask) != 0) {
				gamepadPressed = true;
			}
		}
		else {
			// Режим "И" (+): ВСЕ кнопки хоткея должны быть зажаты одновременно
			if ((PrimaryGamepad.InputState.buttons & rawMask) == rawMask) {
				if ((AppStatus.JustPressedButtons & rawMask) != 0) {
					bool isSingleModifier = (rawMask == JSMASK_CAPTURE || rawMask == JSMASK_HOME || rawMask == JSMASK_PS);
					if (!isSingleModifier || (PrimaryGamepad.InputState.buttons & ~(JSMASK_CAPTURE | JSMASK_HOME | JSMASK_PS)) == 0) {
						gamepadPressed = true;
					}
				}
			}
		}
	}

	if (kbdPressed || gamepadPressed) {
		AppStatus.SkipPollCount = AppStatus.SkipPollTimeOut;
		return true;
	}
	return false;
}

/*inline void ProcessSmartButton(bool isPhysicallyPressed, //@134
	unsigned int shortXboxBind, unsigned int longXboxBind, DWORD* outXboxButtons,
	Button* kbmButtonState, bool DontResetInputState,
	SmartButtonTracker &tracker, int frameTimeMs, int longPressTimeoutMs)
{
	bool hasLongPress = (longXboxBind != 0) || (kbmButtonState != nullptr && kbmButtonState->LongKeyCode != 0);

	if (!hasLongPress) {
		if (outXboxButtons && isPhysicallyPressed) *outXboxButtons |= shortXboxBind;
		if (kbmButtonState) KeyPress(kbmButtonState->KeyCode, DontResetInputState && isPhysicallyPressed, kbmButtonState, true);
		return;
	}

	const int VIRTUAL_TAP_MS = 50;

	if (isPhysicallyPressed) {
		if (!tracker.longFired) {
			tracker.holdTimer += frameTimeMs;
			if (tracker.holdTimer >= longPressTimeoutMs) {
				tracker.longFired = true; // Триггерим Long Press
			}
		}

		// Шлём долгое нажатие (используем независимый tracker.longKbmState!)
		if (tracker.longFired) {
			if (outXboxButtons && longXboxBind != XINPUT_GAMEPAD_EMPTY) *outXboxButtons |= longXboxBind;
			if (kbmButtonState && kbmButtonState->LongKeyCode != 0) {
				KeyPress(kbmButtonState->LongKeyCode, DontResetInputState && true, &tracker.longKbmState, true);
			}
		}
	}
	else {
		// Кнопку отпустили
		if (tracker.holdTimer > 0 && !tracker.longFired) {
			tracker.tapTimer = VIRTUAL_TAP_MS;
		}

		// Отпускаем Long Press клавишу, если она была зажата
		if (tracker.longFired && kbmButtonState && kbmButtonState->LongKeyCode != 0) {
			KeyPress(kbmButtonState->LongKeyCode, false, &tracker.longKbmState, true);
		}

		tracker.holdTimer = 0;
		tracker.longFired = false;
	}

	// Шлём короткий клик (Short Press)
	bool isVirtualTapActive = (tracker.tapTimer > 0);

	if (isVirtualTapActive) {
		if (outXboxButtons && shortXboxBind != XINPUT_GAMEPAD_EMPTY) *outXboxButtons |= shortXboxBind;
		tracker.tapTimer -= frameTimeMs;
	}

	// Обработка короткой клавиши (использует свой собственный kbmButtonState)
	if (kbmButtonState && kbmButtonState->KeyCode != 0) {
		KeyPress(kbmButtonState->KeyCode, DontResetInputState && isVirtualTapActive, kbmButtonState, true);
	}
}*/

inline void ProcessSmartButton(bool isPhysicallyPressed,
	unsigned int shortXboxBind, unsigned int longXboxBind, DWORD* outXboxButtons,
	Button* kbmButtonState, SmartButtonTracker &tracker, int frameTimeMs, int longPressTimeoutMs)
{
	// MUTE (XINPUT_GAMEPAD_EMPTY или KBM_MUTE) — это полноценное долгое нажатие!
	bool hasXboxLong = (longXboxBind != 0);
	bool hasKbmLong = (kbmButtonState != nullptr && kbmButtonState->LongKeyCode != 0);
	bool hasAnyLong = hasXboxLong || hasKbmLong;

	// 1. БЫСТРЫЙ ПУТЬ: Долгого нажатия нет вообще
	if (!hasAnyLong) {
		if (outXboxButtons && isPhysicallyPressed && shortXboxBind != 0 && shortXboxBind != XINPUT_GAMEPAD_EMPTY) {
			*outXboxButtons |= shortXboxBind;
		}
		if (kbmButtonState && kbmButtonState->KeyCode != 0 && kbmButtonState->KeyCode != KBM_MUTE) {
			KeyPress(kbmButtonState->KeyCode, isPhysicallyPressed, kbmButtonState);
		}
		return;
	}

	// 2. ОБЩИЙ ФИЗИЧЕСКИЙ ТАЙМЕР УДЕРЖАНИЯ КНОПКИ
	const int VIRTUAL_TAP_MS = 50;

	if (isPhysicallyPressed) {
		if (!tracker.longFired) {
			tracker.holdTimer += frameTimeMs;
			if (tracker.holdTimer >= longPressTimeoutMs) {
				tracker.longFired = true;
			}
		}
	}
	else {
		// Кнопку отпустили
		if (tracker.holdTimer > 0 && !tracker.longFired) {
			tracker.tapTimer = VIRTUAL_TAP_MS;
		}
		if (tracker.longFired && hasKbmLong && kbmButtonState && kbmButtonState->LongKeyCode != KBM_MUTE) {
			KeyPress(kbmButtonState->LongKeyCode, false, &tracker.longKbmState);
		}
		tracker.holdTimer = 0;
		tracker.longFired = false;
	}

	bool isVirtualTapActive = (tracker.tapTimer > 0);
	if (isVirtualTapActive) {
		tracker.tapTimer -= frameTimeMs;
	}

	// 3. НЕЗАВИСИМЫЙ КАНАЛ XBOX
	if (outXboxButtons) {
		if (hasXboxLong) {
			// Если сработал LongPress и это НЕ MUTE — зажимаем кнопку
			if (tracker.longFired) {
				if (longXboxBind != 0 && longXboxBind != XINPUT_GAMEPAD_EMPTY) {
					*outXboxButtons |= longXboxBind;
				}
			}
			// При быстром тапе — отстреливаем 50 мс короткой кнопки
			else if (isVirtualTapActive) {
				if (shortXboxBind != 0 && shortXboxBind != XINPUT_GAMEPAD_EMPTY) {
					*outXboxButtons |= shortXboxBind;
				}
			}
		}
		else {
			// Долгого нажатия нет: честное удержание
			if (isPhysicallyPressed && shortXboxBind != 0 && shortXboxBind != XINPUT_GAMEPAD_EMPTY) {
				*outXboxButtons |= shortXboxBind;
			}
		}
	}

	// 4. НЕЗАВИСИМЫЙ КАНАЛ KEYBOARD & MOUSE
	if (kbmButtonState) {
		if (hasKbmLong) {
			// Долгое нажатие (KeyDown при удержании, KeyUp при физическом отпускании)
			if (tracker.longFired) {
				if (kbmButtonState->LongKeyCode != 0 && kbmButtonState->LongKeyCode != KBM_MUTE) {
					KeyPress(kbmButtonState->LongKeyCode, true, &tracker.longKbmState);
				}
			}

			// Короткий тап: честный 50-мс импульс (KeyDown пока тикает tapTimer, KeyUp когда таймер истёк)
			if (kbmButtonState->KeyCode != 0 && kbmButtonState->KeyCode != KBM_MUTE) {
				KeyPress(kbmButtonState->KeyCode, isVirtualTapActive, kbmButtonState);
			}
		}
		else {
			// Долгого нажатия нет: честное удержание 1-в-1
			if (kbmButtonState->KeyCode != 0 && kbmButtonState->KeyCode != KBM_MUTE) {
				KeyPress(kbmButtonState->KeyCode, isPhysicallyPressed, kbmButtonState);
			}
		}
	}
}

// Глобальный сброс всех зажатых виртуальных клавиш (при смене профилей / дисконнекте)
/*inline void ReleaseAllKbmKeys(AdvancedGamepad& Gamepad) {
	auto SafeRelease = [](Button& btn) {
		if (btn.isDown && btn.KeyCode != 0) KeyPress(btn.KeyCode, false, &btn);
	};
	SafeRelease(Gamepad.ButtonsStates.LeftBumper);
	SafeRelease(Gamepad.ButtonsStates.RightBumper);
	SafeRelease(Gamepad.ButtonsStates.LeftTrigger);
	SafeRelease(Gamepad.ButtonsStates.RightTrigger);
	SafeRelease(Gamepad.ButtonsStates.Back);
	SafeRelease(Gamepad.ButtonsStates.Start);
	SafeRelease(Gamepad.ButtonsStates.A);
	SafeRelease(Gamepad.ButtonsStates.B);
	SafeRelease(Gamepad.ButtonsStates.X);
	SafeRelease(Gamepad.ButtonsStates.Y);
	SafeRelease(Gamepad.ButtonsStates.DPADUp);
	SafeRelease(Gamepad.ButtonsStates.DPADDown);
	SafeRelease(Gamepad.ButtonsStates.DPADLeft);
	SafeRelease(Gamepad.ButtonsStates.DPADRight);
	SafeRelease(Gamepad.ButtonsStates.LeftStick);
	SafeRelease(Gamepad.ButtonsStates.RightStick);
	SafeRelease(Gamepad.ButtonsStates.JCSL);
	SafeRelease(Gamepad.ButtonsStates.JCSR);
	SafeRelease(Gamepad.ButtonsStates.HOME);
	SafeRelease(Gamepad.ButtonsStates.CAPTURE);
	SafeRelease(Gamepad.ButtonsStates.DSEdgeL4);
	SafeRelease(Gamepad.ButtonsStates.DSEdgeR4);
	SafeRelease(Gamepad.ButtonsStates.Up);
	SafeRelease(Gamepad.ButtonsStates.Down);
	SafeRelease(Gamepad.ButtonsStates.Left);
	SafeRelease(Gamepad.ButtonsStates.Right);
	SafeRelease(Gamepad.ButtonsStates.LeftStickUp);
	SafeRelease(Gamepad.ButtonsStates.LeftStickDown);
	SafeRelease(Gamepad.ButtonsStates.LeftStickLeft);
	SafeRelease(Gamepad.ButtonsStates.LeftStickRight);
	SafeRelease(Gamepad.ButtonsStates.RightStickUp);
	SafeRelease(Gamepad.ButtonsStates.RightStickDown);
	SafeRelease(Gamepad.ButtonsStates.RightStickLeft);
	SafeRelease(Gamepad.ButtonsStates.RightStickRight);
	SafeRelease(Gamepad.ButtonsStates.MeleeGesture);
	SafeRelease(Gamepad.ButtonsStates.AutoSprint);
}*/

//@143 Глобальный сброс всех зажатых виртуальных клавиш (Regular + LongPress) и таймеров трекеров
inline void ReleaseAllKbmKeys(AdvancedGamepad& Gamepad) {
	// Сброс Smart-кнопок: отпускает и короткую клавишу, и LongPress, и обнуляет таймеры
	auto ResetSmartButton = [](Button& btn, SmartButtonTracker& tracker) {
		if (btn.isDown && btn.KeyCode != 0 && btn.KeyCode != KBM_MUTE) {
			KeyPress(btn.KeyCode, false, &btn);
		}
		if (tracker.longKbmState.isDown && btn.LongKeyCode != 0 && btn.LongKeyCode != KBM_MUTE) {
			KeyPress(btn.LongKeyCode, false, &tracker.longKbmState);
		}
		tracker.holdTimer = 0;
		tracker.longFired = false;
		tracker.tapTimer = 0;
	};

	// Сброс простых кнопок (стики, жесты)
	auto SafeReleaseSimple = [](Button& btn) {
		if (btn.isDown && btn.KeyCode != 0 && btn.KeyCode != KBM_MUTE) {
			KeyPress(btn.KeyCode, false, &btn);
		}
	};

	// 1. Сброс всех Smart кнопок вместе с их LongPress состояниями
	ResetSmartButton(Gamepad.ButtonsStates.LeftBumper, Gamepad.Trackers.L);
	ResetSmartButton(Gamepad.ButtonsStates.RightBumper, Gamepad.Trackers.R);
	ResetSmartButton(Gamepad.ButtonsStates.LeftTrigger, Gamepad.Trackers.ZL);
	ResetSmartButton(Gamepad.ButtonsStates.RightTrigger, Gamepad.Trackers.ZR);
	ResetSmartButton(Gamepad.ButtonsStates.Back, Gamepad.Trackers.Back);
	ResetSmartButton(Gamepad.ButtonsStates.Start, Gamepad.Trackers.Start);
	ResetSmartButton(Gamepad.ButtonsStates.A, Gamepad.Trackers.A);
	ResetSmartButton(Gamepad.ButtonsStates.B, Gamepad.Trackers.B);
	ResetSmartButton(Gamepad.ButtonsStates.X, Gamepad.Trackers.X);
	ResetSmartButton(Gamepad.ButtonsStates.Y, Gamepad.Trackers.Y);
	ResetSmartButton(Gamepad.ButtonsStates.DPADUp, Gamepad.Trackers.DPADUp);
	ResetSmartButton(Gamepad.ButtonsStates.DPADDown, Gamepad.Trackers.DPADDown);
	ResetSmartButton(Gamepad.ButtonsStates.DPADLeft, Gamepad.Trackers.DPADLeft);
	ResetSmartButton(Gamepad.ButtonsStates.DPADRight, Gamepad.Trackers.DPADRight);
	ResetSmartButton(Gamepad.ButtonsStates.LeftStick, Gamepad.Trackers.L3);
	ResetSmartButton(Gamepad.ButtonsStates.RightStick, Gamepad.Trackers.R3);
	ResetSmartButton(Gamepad.ButtonsStates.JCSL, Gamepad.Trackers.JCSL);
	ResetSmartButton(Gamepad.ButtonsStates.JCSR, Gamepad.Trackers.JCSR);
	ResetSmartButton(Gamepad.ButtonsStates.HOME, Gamepad.Trackers.HOME);
	ResetSmartButton(Gamepad.ButtonsStates.CAPTURE, Gamepad.Trackers.CAPTURE);
	ResetSmartButton(Gamepad.ButtonsStates.DSEdgeL4, Gamepad.Trackers.DSEdgeL4);
	ResetSmartButton(Gamepad.ButtonsStates.DSEdgeR4, Gamepad.Trackers.DSEdgeR4);

	// 2. Сброс простых кнопок стиков и системных жестов
	SafeReleaseSimple(Gamepad.ButtonsStates.Up);
	SafeReleaseSimple(Gamepad.ButtonsStates.Down);
	SafeReleaseSimple(Gamepad.ButtonsStates.Left);
	SafeReleaseSimple(Gamepad.ButtonsStates.Right);
	SafeReleaseSimple(Gamepad.ButtonsStates.LeftStickUp);
	SafeReleaseSimple(Gamepad.ButtonsStates.LeftStickDown);
	SafeReleaseSimple(Gamepad.ButtonsStates.LeftStickLeft);
	SafeReleaseSimple(Gamepad.ButtonsStates.LeftStickRight);
	SafeReleaseSimple(Gamepad.ButtonsStates.RightStickUp);
	SafeReleaseSimple(Gamepad.ButtonsStates.RightStickDown);
	SafeReleaseSimple(Gamepad.ButtonsStates.RightStickLeft);
	SafeReleaseSimple(Gamepad.ButtonsStates.RightStickRight);
	SafeReleaseSimple(Gamepad.ButtonsStates.MeleeGesture);
	SafeReleaseSimple(Gamepad.ButtonsStates.AutoSprint);
}

inline int KeyNameToKeyCode(std::string KeyName) {
	std::transform(KeyName.begin(), KeyName.end(), KeyName.begin(), ::toupper);

	std::unordered_map<std::string, int> KeyMap = {
		{"NONE", 0},
		{"MUTE", KBM_MUTE},	//@134
		{"MOUSE-LEFT", VK_MOUSE_LEFT},
		{"MOUSE-RIGHT", VK_MOUSE_RIGHT},
		{"MOUSE-MIDDLE", VK_MOUSE_MIDDLE},
		//{"MOUSE-SIDE1-CLICK", VK_XBUTTON1},
		//{"MOUSE-SIDE2-CLICK", VK_XBUTTON2},
		{"MOUSE-WHEEL-UP", VK_MOUSE_WHEEL_UP},
		{"MOUSE-WHEEL-DOWN", VK_MOUSE_WHEEL_DOWN},

		{"ESCAPE", VK_ESCAPE},
		{"F1", VK_F1},
		{"F2", VK_F2},
		{"F3", VK_F3},
		{"F4", VK_F4},
		{"F5", VK_F5},
		{"F6", VK_F6},
		{"F7", VK_F7},
		{"F8", VK_F8},
		{"F9", VK_F9},
		{"F10", VK_F10},
		{"F11", VK_F11},
		{"F12", VK_F12},

		{"~", 192},
		{"1", '1'},
		{"2", '2'},
		{"3", '3'},
		{"4", '4'},
		{"5", '5'},
		{"6", '6'},
		{"7", '7'},
		{"8", '8'},
		{"9", '9'},
		{"0", '0'},
		{"-", 189},
		{"=", 187},

		{"TAB", VK_TAB},
		{"CAPS-LOCK", VK_CAPITAL},
		{"SHIFT", VK_SHIFT},
		{"LSHIFT", VK_LSHIFT},
		{"RSHIFT", VK_RSHIFT},
		{"CTRL", VK_CONTROL},
		{"LCTRL", VK_LCONTROL},
		{"RCTRL", VK_RCONTROL},

		{"WIN", VK_START_MENU},
		{"ALT", VK_MENU},
		{"LALT", VK_LMENU},
		{"RALT", VK_RMENU},
		{"SPACE", VK_SPACE},
		{"ENTER", VK_RETURN},
		{"BACKSPACE", VK_BACK},

		{"Q", 'Q'},
		{"W", 'W'},
		{"E", 'E'},
		{"R", 'R'},
		{"T", 'T'},
		{"Y", 'Y'},
		{"U", 'U'},
		{"I", 'I'},
		{"O", 'O'},
		{"P", 'P'},
		{"[", 219},
		{"]", 221},
		{"A", 'A'},
		{"S", 'S'},
		{"D", 'D'},
		{"F", 'F'},
		{"G", 'G'},
		{"H", 'H'},
		{"J", 'J'},
		{"K", 'K'},
		{"L", 'L'},

		// Клавиша Ж / ; (VK_OEM_1 = 186)
		{":", 186},
		{";", 186},
		{"SEMICOLON", 186},

		// Клавиша Э / ' (VK_OEM_7 = 222)
		{"'", 222},
		{"APOSTROPHE", 222},
		{"QUOTE", 222},

		{"\\", 220},
		{"BACKSLASH", 220},
		{"Z", 'Z'},
		{"X", 'X'},
		{"C", 'C'},
		{"V", 'V'},
		{"B", 'B'},
		{"N", 'N'},
		{"M", 'M'},

		// Клавиша Б / , (VK_OEM_COMMA = 188)
		{"<", 188},
		{",", 188},
		{"COMMA", 188},

		// Клавиша Ю / . (VK_OEM_PERIOD = 190)
		{">", 190},
		{".", 190},
		{"PERIOD", 190},
		{"DOT", 190},

		// Клавиша / и ? (VK_OEM_2 = 191)
		{"?", 191},
		{"/", 191},
		{"SLASH", 191},

		{"PRINTSCREEN", VK_SNAPSHOT},
		{"SCROLL-LOCK", VK_SCROLL},
		{"PAUSE", VK_PAUSE},
		{"INSERT", VK_INSERT},
		{"HOME", VK_HOME},
		{"DELETE", VK_DELETE},
		{"END", VK_END},
		{"PAGE-UP", VK_PRIOR},
		{"PAGE-DOWN", VK_NEXT},
		{ "PAGEUP", VK_PRIOR },
		{ "PGUP", VK_PRIOR },
		{ "PAGE-DOWN", VK_NEXT },
		{ "PAGEDOWN", VK_NEXT },
		{ "PGDN", VK_NEXT },
		{ "PGDOWN", VK_NEXT },

		{"UP", VK_UP},
		{"DOWN", VK_DOWN},
		{"LEFT", VK_LEFT},
		{"RIGHT", VK_RIGHT},

		{"NUM-LOCK", VK_NUMLOCK},
		{"NUMPAD0", VK_NUMPAD0},
		{"NUMPAD1", VK_NUMPAD1},
		{"NUMPAD2", VK_NUMPAD2},
		{"NUMPAD3", VK_NUMPAD3},
		{"NUMPAD4", VK_NUMPAD4},
		{"NUMPAD5", VK_NUMPAD5},
		{"NUMPAD6", VK_NUMPAD6},
		{"NUMPAD7", VK_NUMPAD7},
		{"NUMPAD8", VK_NUMPAD8},
		{"NUMPAD9", VK_NUMPAD9},

		{"NUMPAD-DIVIDE", VK_DIVIDE},
		{"NUMPAD-MULTIPLY", VK_MULTIPLY},
		{"NUMPAD-MINUS", VK_SUBTRACT},
		{"NUMPAD-PLUS", VK_ADD},
		{"NUMPAD-DEL", VK_DECIMAL},
		{"NUMPAD-ENTER", VK_NUMPAD_ENTER },

		// Additional
		{"VOLUME-UP", VK_VOLUME_UP2},
		{"VOLUME-DOWN", VK_VOLUME_DOWN2},
		{"VOLUME-MUTE", VK_VOLUME_MUTE2},
		{ "OSK_KEYBOARD", VK_DISPLAY_KEYBOARD },	//OSK
		{ "JC-KEYBOARD", VK_JC_KEYBOARD },		//@144 Custom JC_keyboard
		{"JC_KEYBOARD", VK_JC_KEYBOARD},
		{ "DESKTOP", VK_HIDE_APPS },
		{ "ALT-F4", VK_CLOSE_APP },
		{ "WIN-TAB", VK_SWITCH_APP },
		{ "TASK-VIEW", VK_SWITCH_APP },
		{ "START", VK_START_MENU },
		{ "ALT-TAB", VK_ALT_TAB },
		{ "TASK-MGR", VK_TASK_MANAGER },
		{ "CHANGE-LANG", VK_CHANGE_LANGUAGE },
		{ "CUT", VK_CUT },
		{ "COPY", VK_COPY },
		{ "PASTE", VK_PASTE },
		{ "UNDO", VK_UNDO },
		{ "NEW-TAB", VK_NEW_TAB },
		{ "CLOSE-TAB", VK_CLOSE_TAB },
		{ "REOPEN-TAB", VK_REOPEN_TAB },
		{ "FULLSCREEN", VK_FULLSCREEN },
		//{ "FULLSCREEN+", VK_FULLSCREEN_PLUS },
		{ "STEAM-SCSHOT", VK_STEAM_SCREENSHOT },
		{ "GAMEBAR", VK_GAMEBAR },
		{ "GAMEBAR-SCSHOT", VK_GAMEBAR_SCREENSHOT },
		{ "GAMEBAR-RECORD", VK_GAMEBAR_RECORD },
		{ "RUN-EXE", VK_RUN_CUSTOM_EXE },
		{ "KILL-EXE", VK_KILL_CUSTOM_EXE },

		// Special
		{"WASD", WASDStickMode},
		{"ARROWS", ArrowsStickMode},
		{"CUSTOM-BUTTONS", CustomStickMode},
		{"NUMPAD-ARROWS", NumpadsStickMode},
		{"MOUSE-LOOK", MouseLookStickMode},
		{"MOUSE-WHEEL", MouseWheelStickMode},

		// Media
		{"NEXT-TRACK", VK_MEDIA_NEXT_TRACK},
		{"PREV-TRACK", VK_MEDIA_PREV_TRACK},
		{"STOP_TRACK", VK_MEDIA_STOP},
		{"PLAY-PAUSE", VK_MEDIA_PLAY_PAUSE},

		// Browser
		{"BROWSER-BACK", VK_BROWSER_BACK},
		{"BROWSER-FORWARD", VK_BROWSER_FORWARD},
		{"BROWSER-REFRESH", VK_BROWSER_REFRESH},
		{"BROWSER-STOP", VK_BROWSER_STOP},
		{"BROWSER-SEARCH", VK_BROWSER_SEARCH},
		{"BROWSER-FAVORITES", VK_BROWSER_FAVORITES},
		{"BROWSER-HOME", VK_BROWSER_HOME}
	};

	if (KeyMap.find(KeyName) != KeyMap.end())
		return KeyMap[KeyName];
	else
		return 0;
}

int XboxKeyNameToXboxKeyCode(std::string KeyName) {
	std::transform(KeyName.begin(), KeyName.end(), KeyName.begin(), ::toupper);

	std::unordered_map<std::string, int> KeyMap = {
		{"NONE", 0},
		{"MUTE", XINPUT_GAMEPAD_EMPTY},      //@134 Fake button, no input
		{"UP", XINPUT_GAMEPAD_DPAD_UP},
		{"DOWN", XINPUT_GAMEPAD_DPAD_DOWN},
		{"LEFT", XINPUT_GAMEPAD_DPAD_LEFT},
		{"RIGHT", XINPUT_GAMEPAD_DPAD_RIGHT},
		{"XBOX", XINPUT_GAMEPAD_GUIDE},
		{"BACK", XINPUT_GAMEPAD_BACK},
		{"START", XINPUT_GAMEPAD_START},
		{"LS", XINPUT_GAMEPAD_LEFT_THUMB},
		{"RS", XINPUT_GAMEPAD_RIGHT_THUMB},
		{"LB", XINPUT_GAMEPAD_LEFT_SHOULDER},
		{"RB", XINPUT_GAMEPAD_RIGHT_SHOULDER},
		{"A", XINPUT_GAMEPAD_A},
		{"B", XINPUT_GAMEPAD_B},
		{"X", XINPUT_GAMEPAD_X},
		{"Y", XINPUT_GAMEPAD_Y},
		{"LT", XINPUT_GAMEPAD_LEFT_TRIGGER},
		{"RT", XINPUT_GAMEPAD_RIGHT_TRIGGER},
		{"LS-UP", XINPUT_GAMEPAD_LEFT_STICK_UP},
		{"LS-DOWN", XINPUT_GAMEPAD_LEFT_STICK_DOWN},
		{"LS-LEFT", XINPUT_GAMEPAD_LEFT_STICK_LEFT},
		{"LS-RIGHT", XINPUT_GAMEPAD_LEFT_STICK_RIGHT},
		{"RS-UP", XINPUT_GAMEPAD_RIGHT_STICK_UP},
		{"RS-DOWN", XINPUT_GAMEPAD_RIGHT_STICK_DOWN},
		{"RS-LEFT", XINPUT_GAMEPAD_RIGHT_STICK_LEFT},
		{"RS-RIGHT", XINPUT_GAMEPAD_RIGHT_STICK_RIGHT}
	};

	if (KeyMap.find(KeyName) != KeyMap.end())
		return KeyMap[KeyName];
	else
		return 0;
}

inline int SonyNintendoKeyNameToJoyShockKeyCode(std::string KeyName) {
	std::transform(KeyName.begin(), KeyName.end(), KeyName.begin(), ::toupper);

	std::unordered_map<std::string, int> KeyMap = {
		{"NONE", 0},	//For All
		{"MUTE", 0xFFFFFFFF},
		{"UP", JSMASK_UP},
		{"DOWN", JSMASK_DOWN},
		{"LEFT", JSMASK_LEFT},
		{"RIGHT", JSMASK_RIGHT},
		{"L3", JSMASK_LCLICK},
		{"R3", JSMASK_RCLICK},	//End For All
		//{"PS", JSMASK_PS},	//Sony
		{"SHARE", JSMASK_SHARE},
		{"OPTIONS", JSMASK_OPTIONS},
		{"L1", JSMASK_L},
		{"R1", JSMASK_R},
		{"CROSS", JSMASK_S}, // A
		{"CIRCLE", JSMASK_E}, // B
		{"SQUARE", JSMASK_W}, // X
		{"TRIANGLE", JSMASK_N}, // Y
		{"L2", JSMASK_ZL},
		{"R2", JSMASK_ZR},
		{"L4", JSMASK_FNL},
		{"R4", JSMASK_FNR},
		{"L", JSMASK_L},	//@110 Nintendo
		{"R", JSMASK_R},
		{"ZL", JSMASK_ZL},
		{"ZR", JSMASK_ZR},
		{"B", JSMASK_S}, // A
		{"A", JSMASK_E}, // B
		{"Y", JSMASK_W}, // X
		{"X", JSMASK_N}, // Y
		{"MINUS", JSMASK_MINUS},
		{"PLUS", JSMASK_PLUS},
		{"SL", JSMASK_SL},
		{"SR", JSMASK_SR},
		{"CAPTURE", JSMASK_CAPTURE},
		{"HOME", JSMASK_HOME}
	};

	/*if (KeyMap.find(KeyName) != KeyMap.end())
		return KeyMap[KeyName];
	else
		return 0;
}*/
	//@104 Новый парсинг для биндингов: "R1+HOME" - комбинация, "B/ZL - или"
	size_t delimPos = KeyName.find_first_of("+/");
	if (delimPos != std::string::npos) {
		char delim = KeyName[delimPos]; //@??? - fix for /
		std::string key1 = KeyName.substr(0, delimPos);
		std::string key2 = KeyName.substr(delimPos + 1);

		// Удаляем случайные пробелы (если юзер написал "B / ZL")
		key1.erase(std::remove_if(key1.begin(), key1.end(), ::isspace), key1.end());
		key2.erase(std::remove_if(key2.begin(), key2.end(), ::isspace), key2.end());

		int code1 = (KeyMap.find(key1) != KeyMap.end()) ? KeyMap[key1] : 0;
		int code2 = (KeyMap.find(key2) != KeyMap.end()) ? KeyMap[key2] : 0;

		//@??? Если разделитель не "+", помечаем 31-й бит как флаг "ИЛИ" (OR)
		if (delim != '+') {
			return (code1 | code2) | 0x80000000;
		}
		return code1 | code2;
	}
	else {
		KeyName.erase(std::remove_if(KeyName.begin(), KeyName.end(), ::isspace), KeyName.end());
		if (KeyMap.find(KeyName) != KeyMap.end())
			return KeyMap[KeyName];
		else
			return 0;
	}
}

/*int JoyKeyNameToKeyCode(std::string KeyName) {
	std::unordered_map<std::string, int> KeyMap = {
		{"0", 0},
		{"1", JOY_BUTTON1},
		{"2", JOY_BUTTON2},
		{"3", JOY_BUTTON3},
		{"4", JOY_BUTTON4},
		{"5", JOY_BUTTON5},
		{"6", JOY_BUTTON6},
		{"7", JOY_BUTTON7},
		{"8", JOY_BUTTON8},
		{"9", JOY_BUTTON9},
		{"10", JOY_BUTTON10},
		{"11", JOY_BUTTON11},
		{"12", JOY_BUTTON12},
		{"13", JOY_BUTTON13},
		{"14", JOY_BUTTON14},
		{"15", JOY_BUTTON15},
		{"16", JOY_BUTTON16},
		{"17", JOY_BUTTON17},
		{"18", JOY_BUTTON18},
		{"19", JOY_BUTTON19},
		{"20", JOY_BUTTON20},
		{"21", JOY_BUTTON21},
		{"22", JOY_BUTTON22},
		{"23", JOY_BUTTON23},
		{"24", JOY_BUTTON24},
		{"25", JOY_BUTTON25},
		{"26", JOY_BUTTON26},
		{"27", JOY_BUTTON27},
		{"28", JOY_BUTTON28},
		{"29", JOY_BUTTON29},
		{"30", JOY_BUTTON30},
		{"31", JOY_BUTTON31},
		{"32", JOY_BUTTON32}
	};

	if (KeyMap.find(KeyName) != KeyMap.end())
		return KeyMap[KeyName];
	else
		return 0;
}*/

// https://github.com/JibbSmart/JoyShockLibrary/blob/master/JoyShockLibrary/JoyShock.cpp
uint32_t crc_table[256] = {
		0x00000000, 0x77073096, 0xEE0E612C, 0x990951BA,
		0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3,
		0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E, 0x97D2D988,
		0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91,
		0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE,
		0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7,
		0x136C9856, 0x646BA8C0, 0xFD62F97A, 0x8A65C9EC,
		0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
		0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172,
		0x3C03E4D1, 0x4B04D447, 0xD20D85FD, 0xA50AB56B,
		0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940,
		0x32D86CE3, 0x45DF5C75, 0xDCD60DCF, 0xABD13D59,
		0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116,
		0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F,
		0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924,
		0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
		0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A,
		0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433,
		0x7807C9A2, 0x0F00F934, 0x9609A88E, 0xE10E9818,
		0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
		0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E,
		0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457,
		0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA, 0xFCB9887C,
		0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,
		0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2,
		0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB,
		0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0,
		0x44042D73, 0x33031DE5, 0xAA0A4C5F, 0xDD0D7CC9,
		0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086,
		0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F,
		0x5EDEF90E, 0x29D9C998, 0xB0D09822, 0xC7D7A8B4,
		0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
		0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A,
		0xEAD54739, 0x9DD277AF, 0x04DB2615, 0x73DC1683,
		0xE3630B12, 0x94643B84, 0x0D6D6A3E, 0x7A6A5AA8,
		0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
		0xF00F9344, 0x8708A3D2, 0x1E01F268, 0x6906C2FE,
		0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7,
		0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC,
		0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5,
		0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252,
		0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B,
		0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6, 0x41047A60,
		0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79,
		0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236,
		0xCC0C7795, 0xBB0B4703, 0x220216B9, 0x5505262F,
		0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04,
		0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,
		0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x026D930A,
		0x9C0906A9, 0xEB0E363F, 0x72076785, 0x05005713,
		0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0x0CB61B38,
		0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0x0BDBDF21,
		0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E,
		0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777,
		0x88085AE6, 0xFF0F6A70, 0x66063BCA, 0x11010B5C,
		0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
		0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2,
		0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB,
		0xAED16A4A, 0xD9D65ADC, 0x40DF0B66, 0x37D83BF0,
		0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9,
		0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6,
		0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF,
		0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94,
		0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D
};

// https://docs.microsoft.com/en-us/openspecs/office_protocols/ms-abs/06966aa2-70da-4bf9-8448-3355f277cd77 & https://github.com/JibbSmart/JoyShockLibrary/blob/master/JoyShockLibrary/JoyShock.cpp
uint32_t crc_32(unsigned char* buf, int length) {
	uint32_t result = 0xFFFFFFFF;
	int index = 0;
	while (index < length) {
		result = crc_table[(result & 0xFF) ^ buf[index]] ^ (result >> 8);
		index++;
	}
	return result ^ 0xFFFFFFFF;
}

inline bool IsKeyPressed(int KeyCode) {
	return (GetAsyncKeyState(KeyCode) & 0x8000) != 0;
}

inline unsigned int WebColorToRGB(const std::string& webColor) {
	if (webColor.empty() || webColor[0] == '#' || webColor.length() != 6) return 0;

	unsigned char red, green, blue;
	char buf[3] = { 0 };

	buf[0] = webColor[0], buf[1] = webColor[1];
	red = static_cast<unsigned char>(strtol(buf, NULL, 16));

	buf[0] = webColor[2], buf[1] = webColor[3];
	green = static_cast<unsigned char>(strtol(buf, NULL, 16));

	buf[0] = webColor[4], buf[1] = webColor[5];
	blue = static_cast<unsigned char>(strtol(buf, NULL, 16));

	return (red << 16) | (green << 8) | blue;
}

inline float ClampFloat(float Value, float Min, float Max)
{
	if (Value > Max)
		Value = Max;
	else if (Value < Min)
		Value = Min;
	return Value;
}

inline float DeadZoneAxis(float StickAxis, float DeadZoneValue) // Possibly wrong
{
	if (StickAxis > 0) {
		StickAxis -= DeadZoneValue;
		if (StickAxis < 0)
			StickAxis = 0.0f;
	} else if (StickAxis < 0) {
		StickAxis += DeadZoneValue;
		if (StickAxis > 0)
			StickAxis = 0.0f;
	}
	return StickAxis * 1 / (1.0f - DeadZoneValue); // 1 - max value of stick
}

/*double RadToDeg(double Rad)
{
	return Rad / 3.14159265358979323846 * 180.0;
}*/

inline double OffsetYPR(double Angle1, double Angle2) // CalcMotionStick
{
	Angle1 -= Angle2;
	if (Angle1 < -3.14159265358979323846)
		Angle1 += 2 * 3.14159265358979323846;
	else if (Angle1 > 3.14159265358979323846)
		Angle1 -= 2 * 3.14159265358979323846;
	return Angle1;
}

/*SHORT ToLeftStick(double Value, float WheelAngle)
{
	int LeftAxisX = trunc((32767 / WheelAngle) * Value);
	if (LeftAxisX < -32767)
		LeftAxisX = -32767;
	else if (LeftAxisX > 32767)
		LeftAxisX = 32767;
	return LeftAxisX;
}*/

/*inline float CalcMotionStick(float gravA, float gravB, float wheelAngle, float offsetAxis) {
	float angleRadians = wheelAngle * (3.14159f / 180.0f); // To radians

	float normalizedValue = OffsetYPR(atan2f(gravA, gravB), offsetAxis) / angleRadians;

	if (normalizedValue > 1.0f)
		normalizedValue = 1.0f;
	else if (normalizedValue < -1.0f)
		normalizedValue = -1.0f;

	return normalizedValue;
}*/

//@121 хелпер для исключения завала осей (компенсация Pitch)
inline float GetCompensatedAngle(float gravA, float gravB, float gravC) {
	float signB = (gravB >= 0.0f) ? 1.0f : -1.0f;
	float adjustedGravB = signB * sqrtf(gravB * gravB + gravC * gravC);
	return atan2f(gravA, adjustedGravB);
}
//@121 Новый CalcMotionStick с блекджеком и шлюхами
inline float CalcMotionStick(float gravA, float gravB, float gravC, float maxAngleDeg, float offsetRad, float& prevAngle, float& cumulativeOffset, bool& isInit, bool isManualCalibrated, float linearityWheel) {
	// 1. Вычисляем текущий физический угол наклона руля в радианах [-PI, PI] с компенсацией или без
	float currentAngleRad;
	if (isManualCalibrated) {
		// Прецизионный режим с компенсацией Pitch
		currentAngleRad = GetCompensatedAngle(gravA, gravB, gravC);
	}
	else {
		// Оригинальный прощающий авто-режим автора
		currentAngleRad = atan2f(gravA, gravB);
	}

	// 2. Инициализация при первом проходе
	if (!isInit) {
		prevAngle = currentAngleRad;
		cumulativeOffset = 0.0f;
		isInit = true;
	}

	// 3. Вычисляем дельту между кадрами
	float delta = currentAngleRad - prevAngle;

	// Находим реальное физическое смещение, нормализованное в [-PI, PI]
	float physicalDelta = delta;
	while (physicalDelta > 3.14159265f) physicalDelta -= 6.2831853f;
	while (physicalDelta < -3.14159265f) physicalDelta += 6.2831853f;

	// 4. Фильтр шума (отсекаем нефизические прыжки от встрясок акселерометра > 45 градусов за кадр)
	if (fabsf(physicalDelta) < 0.78539816f) { // 0.78539816 рад = 45 градусов
		// Если движение плавное, выполняем развертывание фазы при переходе через 180°
		if (delta < -3.14159265f) {
			cumulativeOffset += 6.2831853f;
		}
		else if (delta > 3.14159265f) {
			cumulativeOffset -= 6.2831853f;
		}
		prevAngle = currentAngleRad;
	}

	// Жесткий лимит на величину накопителя (Ceiling Limit)
	if (cumulativeOffset > 6.2831853f) {
		cumulativeOffset = 6.2831853f;
	}
	else if (cumulativeOffset < -6.2831853f) {
		cumulativeOffset = -6.2831853f;
	}

	// Автоматическое «самолечение» в центре (Self-healing on Center)
	float absDistToCenter = abs(currentAngleRad - offsetRad);
	while (absDistToCenter > 3.14159265f) absDistToCenter -= 6.2831853f;
	absDistToCenter = abs(absDistToCenter);

	if (absDistToCenter < 0.4363323f) { // 0.4363323 рад = 25 градусов
		cumulativeOffset = 0.0f;
	}

	// 5. Непрерывный угол с учетом всех оборотов и самолечения
	float continuousAngle = currentAngleRad + cumulativeOffset;

	// 6. Находим разницу относительно калибровки нуля
	float diffRad = continuousAngle - offsetRad;

	// 7. Переводим максимальный рабочий угол в радианы
	float maxAngleRad = maxAngleDeg * 0.0174532925f;

	if (maxAngleRad <= 0.001f) return 0.0f;

	// 8. Линейно масштабируем угол в диапазон [-1.0f, 1.0f]
	float output = diffRad / maxAngleRad;

	// Применяем кривую нелинейности для руля
	output = ApplyLinearity(output, linearityWheel);

	// 9. Ограничиваем рамками аналогового стика
	if (output > 1.0f) output = 1.0f;
	if (output < -1.0f) output = -1.0f;

	return output;
}
inline  void WindowToCenter() {
	HWND hWndConsole = GetConsoleWindow();
	//if (hWndConsole == NULL) return 1;

	RECT desktop;
	const HWND hDesktop = GetDesktopWindow();
	GetWindowRect(hDesktop, &desktop);
	int screenWidth = desktop.right;
	int screenHeight = desktop.bottom;

	RECT consoleRect;
	GetWindowRect(hWndConsole, &consoleRect);
	int consoleWidth = consoleRect.right - consoleRect.left;
	int consoleHeight = consoleRect.bottom - consoleRect.top;

	MoveWindow(hWndConsole, (screenWidth - consoleWidth) / 2, (screenHeight - consoleHeight) / 2, consoleWidth, consoleHeight, TRUE);
}

//@116 For Translation
// Нативное чтение UTF-16 LE BOM файлов через системное Windows API
inline std::string ReadIniStringW(const std::string& section, const std::string& key, const std::string& default_val, const std::string& file_path) {
	// 1. Преобразуем входящие std::string в std::wstring для вызова Wide-функций Windows API
	std::wstring wSection(section.begin(), section.end());
	std::wstring wKey(key.begin(), key.end());
	std::wstring wDefault(default_val.begin(), default_val.end());
	std::wstring wFile(file_path.begin(), file_path.end());

	// 2. Windows API требует абсолютный путь к INI-файлу
	wchar_t absPath[MAX_PATH];
	GetFullPathNameW(wFile.c_str(), MAX_PATH, absPath, NULL);

	// 3. Вызываем системную функцию чтения INI (она нативно и без проблем понимает UTF-16 LE BOM)
	wchar_t buffer[2048] = { 0 };
	GetPrivateProfileStringW(wSection.c_str(), wKey.c_str(), wDefault.c_str(), buffer, 2048, absPath);

	// 4. Переводим прочитанную UTF-16 строку в UTF-8 для корректного вывода в консоль
	int size_needed = WideCharToMultiByte(CP_UTF8, 0, buffer, -1, NULL, 0, NULL, NULL);
	if (size_needed <= 0) return default_val;

	std::string strTo(size_needed - 1, 0);
	WideCharToMultiByte(CP_UTF8, 0, buffer, -1, &strTo[0], size_needed, NULL, NULL);

	return strTo;
}

// Вспомогательная функция для замены текстовых управляющих кодов на реальные системные байты
inline std::string ProcessEscapeSequences(std::string str) {
	std::string result = "";
	for (size_t i = 0; i < str.length(); ++i) {
		if (str[i] == '\\' && i + 1 < str.length()) {
			if (str[i + 1] == 'n') {
				result += '\n';
				i++;
			}
			else if (str[i + 1] == 't') {
				result += '\t';
				i++;
			}
			else if (str[i + 1] == '\"') {
				result += '\"';
				i++;
			}
			else if (str[i + 1] == '\\') {
				result += '\\';
				i++;
			}
			else if (i + 3 < str.length() && str[i + 1] == '0' && str[i + 2] == '3' && str[i + 3] == '3') {
				result += '\033';
				i += 3;
			}
			else {
				result += str[i];
			}
		}
		else {
			result += str[i];
		}
	}
	return result;
}

// Главная функция перевода
inline std::string T(const std::string& key, const std::string& default_val) {
	if (AppStatus.LangFile.empty() || AppStatus.LangFile == "english") {
		return ProcessEscapeSequences(default_val);
	}

	std::string path = "Language\\" + AppStatus.LangFile + ".ini";

	// Вызываем наше системное чтение, которое легко прочтет UTF-16 LE BOM файл
	std::string translated = ReadIniStringW("Console", key, default_val, path);

	return ProcessEscapeSequences(translated);
}

#include <vector>
#include <stdarg.h>

// Универсальный и безопасный аналог printf для вывода UTF-8 в консоль Windows
inline void u8printf(const char* format, ...) {
	va_list args;
	va_start(args, format);

	// 1. Форматируем строку (подставляем %s, %d и т.д.) во временный буфер
	int size = vsnprintf(NULL, 0, format, args) + 1;
	va_end(args);

	std::vector<char> buf(size);
	va_start(args, format);
	vsnprintf(buf.data(), size, format, args);
	va_end(args);

	std::string utf8_str(buf.data());

	// 2. Конвертируем готовую UTF-8 строку в UTF-16 для вывода
	int wsize = MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, NULL, 0);
	if (wsize <= 0) return;

	std::wstring wstr(wsize, 0);
	MultiByteToWideChar(CP_UTF8, 0, utf8_str.c_str(), -1, &wstr[0], wsize);

	// 3. Выводим текст напрямую в буфер консоли Windows, работает на ЛЮБЫХ версиях Windows и при ЛЮБЫХ локалях
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD written;
	WriteConsoleW(hOut, wstr.c_str(), (DWORD)wstr.length() - 1, &written, NULL);
}