#include <core/MonoCrashReporter.hh>
#include <vector>

int main( int argc, char** argv )
{
    std::setlocale(LC_ALL, "");
	std::vector<wchar_t*> wargv(argc + 1, nullptr);

	for (int i = 0; i < argc; ++i) {
		std::size_t len = std::mbstowcs(nullptr, argv[i], 0) + 1;
		wargv[i] = new wchar_t[len];
		std::mbstowcs(wargv[i], argv[i], len);
	}

	int res = Monoworks::MonoCrashReporterMain(argc, wargv.data());

	for (wchar_t* p : wargv) delete[] p;
	return res;
}
