#include "CustomSkills/CustomSkillsInterface.h"
#include "CustomSkills/CustomSkillsManager.h"
#include "CustomSkills/Hooks/ActorValue.h"
#include "CustomSkills/Hooks/BeastSkillInfo.h"
#include "CustomSkills/Hooks/Constellation.h"
#include "CustomSkills/Hooks/Legendary.h"
#include "CustomSkills/Hooks/MenuSetup.h"
#include "CustomSkills/Hooks/Navigation.h"
#include "CustomSkills/Hooks/Scaleform.h"
#include "CustomSkills/Hooks/SkillBooks.h"
#include "CustomSkills/Hooks/SkillInfo.h"
#include "CustomSkills/Hooks/SkillProgress.h"
#include "CustomSkills/Hooks/SkillUse.h"
#include "CustomSkills/Hooks/Training.h"
#include "CustomSkills/Hooks/Update.h"
#include "CustomSkills/Serialization.h"
#include "Papyrus/CustomSkills.h"
#include "Papyrus/Events.h"


SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse);
	SKSE::AllocTrampoline(256);

	using namespace CustomSkills;

	CustomSkillsManager::Initialize();

	Update::WriteHooks();
	ActorValue::WriteHooks();
	MenuSetup::WriteHooks();
	Navigation::WriteHooks();
	Constellation::WriteHooks();
	SkillInfo::WriteHooks();
	SkillProgress::WriteHooks();
	Legendary::WriteHooks();
	BeastSkillInfo::WriteHooks();

	Training::WriteHooks();
	SkillBooks::WriteHooks();
	SkillUse::WriteHooks();

	auto* const papyrus = SKSE::GetPapyrusInterface();
	papyrus->Register(
		[](RE::BSScript::IVirtualMachine* a_vm)
		{
			Papyrus::CustomSkills::RegisterFuncs(a_vm);
			Papyrus::Events<RE::TESForm>::RegisterFuncs(a_vm);
			Papyrus::Events<RE::BGSBaseAlias>::RegisterFuncs(a_vm);
			Papyrus::Events<RE::ActiveEffect>::RegisterFuncs(a_vm);

			return true;
		});

	auto* const serialization = SKSE::GetSerializationInterface();
	serialization->SetUniqueID(Serialization::ID);
	serialization->SetFormDeleteCallback(&Serialization::FormDeleteCallback);
	serialization->SetLoadCallback(&Serialization::LoadCallback);
	serialization->SetRevertCallback(&Serialization::RevertCallback);
	serialization->SetSaveCallback(&Serialization::SaveCallback);

	auto* const messaging = SKSE::GetMessagingInterface();
	messaging->RegisterListener(
		[](auto a_msg)
		{
			switch (a_msg->type) {
			case SKSE::MessagingInterface::kInputLoaded:
				Scaleform::WriteHooks();
				break;
			case SKSE::MessagingInterface::kDataLoaded:
				CustomSkillsManager::LoadSkills();
				CustomSkills::Impl::CustomSkillsInterface::Dispatch();
				break;
			}
		});

	return true;
}
