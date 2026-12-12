#include "../Core.hpp"
#include <iostream>
using namespace udm;
// Linked only by the qualification harness against the actual prior Core
// objects. The fixture directory is private; this never opens installed data.
int wmain(int argc,wchar_t** argv){if(argc!=2)return 2;try{Manager m(fs::absolute(argv[1]));m.stop();std::cout<<Json{{"passed",false},{"accepted",true}}.dump()<<"\n";return 1;}catch(const std::exception& e){const std::string error=e.what();const bool refused=(error.find("requires a different application version")!=std::string::npos||error.find("Pending history cleanup requires a compatible application")!=std::string::npos);std::cout<<Json{{"passed",refused},{"accepted",false},{"error",error}}.dump()<<"\n";return refused?0:1;}}
