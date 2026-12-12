#ifdef UDM_CATALOG_FORMAT_BASELINE
#include "LegacyRestore.hpp"
#else
#include "Restore.hpp"
#endif
#include <iostream>
using namespace udm;
int wmain(int argc,wchar_t** argv){if(argc!=4)return 2;Json result;try{auto image=fs::absolute(argv[1]);auto manifest=verifyRecoveryImage(image);Cancel cancel;auto restored=restoreRecoveryImage(image,recoveryDestinations(manifest),fs::absolute(argv[2]),cancel);result={{"restored",true},{"status",str(restored,"Status")}};}catch(const std::exception& e){result={{"restored",false},{"error",e.what()}};}atomicText(fs::absolute(argv[3]),result.dump(2),false);std::cout<<result.dump()<<"\n";return 0;}
