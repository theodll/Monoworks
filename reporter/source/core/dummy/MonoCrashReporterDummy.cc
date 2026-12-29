#include "core/Utils.hh"
#include <core/MonoCrashReporter.hh>

namespace Monoworks 
{

    struct CMonoCrashReporter::Impl 
    {

    };

    CMonoCrashReporter::CMonoCrashReporter() noexcept
		: m_pImpl(nullptr)
	{}

	CMonoCrashReporter::~CMonoCrashReporter() noexcept = default;

	int CMonoCrashReporter::Init( [[maybe_unused]] int argc, [[maybe_unused]] wchar_t** pArgv ) noexcept
	{
        MW_CRASH_REPORTER_INFO("Crash Reporter compiled with dummy backend. Init stage was called.");
        return -2;
	}

	int CMonoCrashReporter::HandleGPUCrash() noexcept
	{
        MW_CRASH_REPORTER_INFO("Crash Reporter compiled with dummy backend. GPU crash occured but was not handled.");
		return -2;
	}


	int CMonoCrashReporter::CheckHeartbeat() noexcept
	{
		return -2;
	}

	int CMonoCrashReporter::DumpCore() noexcept
	{
        MW_CRASH_REPORTER_INFO("Crash Reporter compiled with dummy backend. Core dump instructed but not executed.");
		return  -2;
	}

	int CMonoCrashReporter::ReadPipe( [[maybe_unused]] void* pBuf, [[maybe_unused]] size_t nSize, [[maybe_unused]] size_t* pBytesRead )
	{
		return -2;
	}

	int CMonoCrashReporter::PreDumpSteps() noexcept
	{
		return -2;
	}

	int CMonoCrashReporter::TerminateEngine() noexcept
	{
        MW_CRASH_REPORTER_INFO("Crash Reporter compiled with dummy backend. Engine termination was instructed but not executed.");
		return -2;
	}

	int CMonoCrashReporter::DumpSystemData( [[maybe_unused]] SystemMetaData* pMeta ) noexcept
	{

        pMeta->CPUArch = "Unkown";
        pMeta->nEngineMemory = 0;
        pMeta->nTotalSystemMemory = 0;
        pMeta->nUsedSystemMemory = 0;
		pMeta->nGraphicsVendor = MW_GRAPHICS_VENDOR_UNKNOWN;
        pMeta->ProductName = "Unkown";
        pMeta->ReleaseVersion = "Unkown";

        MW_CRASH_REPORTER_INFO("Crash Reporter compiled with dummy backend. System Data dump was instructed but not executed. (Filled with defined values.)");


		return -2;

	}


	
	int RelocateDump( [[maybe_unused]] const std::filesystem::path& dir ) noexcept
	{
		return -2;
	}


}