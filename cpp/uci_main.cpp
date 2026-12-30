#include "chelo_engine.hpp"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cerrno>
#include <cstdlib>
#include <string>
#include <sstream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <system_error>
#include <cctype>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <unistd.h>
#endif

extern "C" u64 chelo_host_now_ms(){
 return (u64)std::chrono::duration_cast<std::chrono::milliseconds>(
   std::chrono::steady_clock::now().time_since_epoch()).count();
}

using namespace chelo;
namespace fs = std::filesystem;
static Engine engine;
static constexpr const char* START_FEN="rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
static u32 moveOverheadMs=30;

static bool loadFile(const fs::path& path,u8* out,u32 expected){
 std::ifstream f(path,std::ios::binary|std::ios::ate);if(!f)return false;
 const auto end=f.tellg();if(end==std::streampos(-1)||static_cast<u64>(static_cast<std::streamoff>(end))!=expected)return false;
 f.seekg(0,std::ios::beg);if(!f)return false;
 f.read((char*)out,static_cast<std::streamsize>(expected));
 return f.gcount()==static_cast<std::streamsize>(expected);
}
static bool loadFile(const char* path,u8* out,u32 expected){return loadFile(fs::path(path),out,expected);}
static fs::path executablePath(const char* argv0){
#ifdef _WIN32
 std::vector<wchar_t> buffer(32768);
 DWORD length=GetModuleFileNameW(nullptr,buffer.data(),static_cast<DWORD>(buffer.size()));
 if(length>0&&length<buffer.size())return fs::path(std::wstring(buffer.data(),length));
#else
 std::vector<char> buffer(4096);
 const ssize_t length=readlink("/proc/self/exe",buffer.data(),buffer.size()-1);
 if(length>0){buffer[(size_t)length]='\0';return fs::path(buffer.data());}
#endif
 std::error_code ec;fs::path fallback=fs::absolute(fs::path(argv0),ec);
 return ec?fs::path(argv0):fallback;
}
static std::string lowerAscii(std::string value){
 for(char& c:value)c=(char)std::tolower((unsigned char)c);
 return value;
}
static bool tryLoadModel(const fs::path& path,u8* data,Engine& target,u32& loadedBytes,std::string& reason){
 std::ifstream f(path,std::ios::binary|std::ios::ate);
 if(!f){reason="file not found or unreadable";return false;}
 const auto end=f.tellg();
 if(end==std::streampos(-1)){reason="could not determine file size";return false;}
 const auto size=static_cast<u64>(static_cast<std::streamoff>(end));
 if(size!=394776&&size!=3147288){reason="unexpected model size ("+std::to_string(size)+" bytes)";return false;}
 f.seekg(0,std::ios::beg);if(!f){reason="could not seek to model start";return false;}
 f.read(reinterpret_cast<char*>(data),static_cast<std::streamsize>(size));
 if(f.gcount()!=static_cast<std::streamsize>(size)){reason="short or incomplete model read";return false;}
 if(!target.loadModel(data,static_cast<u32>(size))){reason="model header or architecture validation failed";return false;}
 loadedBytes=static_cast<u32>(size);reason.clear();return true;
}
static u64 number(const std::string& s,u64 fallback=0){
 if(s.empty()||s[0]=='-'||s[0]=='+')return fallback;
 errno=0;char* end=nullptr;
 unsigned long long v=std::strtoull(s.c_str(),&end,10);
 return errno==0&&end&&*end==0?(u64)v:fallback;
}
static std::vector<std::string> split(const std::string& line){
 std::istringstream in(line);std::vector<std::string> out;std::string token;
 while(in>>token)out.push_back(token);return out;
}
static bool setPosition(const std::vector<std::string>& t){
 if(t.size()<2)return false;size_t at=1;bool ok=false;
 if(t[at]=="startpos"){ok=engine.setFen(START_FEN);at++;}
 else if(t[at]=="fen"){
  at++;
  std::vector<std::string> fenParts;
  while(at<t.size()&&t[at]!="moves"&&fenParts.size()<6)fenParts.push_back(t[at++]);
  if(fenParts.size()!=4&&fenParts.size()!=6)return false;
  if(fenParts.size()==4){fenParts.push_back("0");fenParts.push_back("1");}
  std::string fen;for(size_t i=0;i<fenParts.size();i++){if(i)fen+=' ';fen+=fenParts[i];}
  ok=engine.setFen(fen.c_str());
 }else return false;
 if(!ok)return false;
 if(at<t.size()&&t[at]=="moves"){
  at++;for(;at<t.size();at++)if(!engine.playUciMove(t[at].c_str()))return false;
 }
 return true;
}
static void doGo(const std::vector<std::string>& t){
 u64 wtime=0,btime=0,winc=0,binc=0,nodes=0,movetime=0,movestogo=0,depth=48;
 bool hasW=false,hasB=false,hasMoveTime=false,hasDepth=false,hasNodes=false;
 for(size_t i=1;i<t.size();i++){
  const std::string& k=t[i];if(i+1>=t.size())continue;u64 v=number(t[i+1]);
  if(k=="wtime"){wtime=v;hasW=true;i++;}
  else if(k=="btime"){btime=v;hasB=true;i++;}
  else if(k=="winc"){winc=v;i++;}
  else if(k=="binc"){binc=v;i++;}
  else if(k=="movetime"){movetime=v;hasMoveTime=true;i++;}
  else if(k=="movestogo"){movestogo=v;i++;}
  else if(k=="nodes"){nodes=v;hasNodes=true;i++;}
  else if(k=="depth"){depth=v;hasDepth=true;i++;}
 }
 if(depth<1)depth=1;if(depth>80)depth=80;
 u32 softMs=0,hardMs=0;
 if(hasMoveTime){
  u64 clampedMove=std::min<u64>(movetime,0xffffffffull);
  u64 usable=clampedMove>moveOverheadMs?clampedMove-moveOverheadMs:clampedMove;
  if(usable<1)usable=1;
  hardMs=(u32)usable;
  softMs=(u32)std::max<u64>(1,usable*78/100);
 }else if(hasW||hasB){
  const bool white=engine.sideToMove()==0;
  u64 remain=std::min<u64>(white?(hasW?wtime:0):(hasB?btime:0),0xffffffffull);
  u64 inc=std::min<u64>(white?winc:binc,0xffffffffull);
  u64 usable=remain>moveOverheadMs?remain-moveOverheadMs:1;
  u64 moves=movestogo?std::min<u64>(movestogo,80):30;
  u64 base=remain/(moves+1)+(inc*3)/4;
  if(base<8)base=8;
  u64 soft=std::max<u64>(5,base*70/100);
  u64 hard=std::max<u64>(soft,base*180/100);
  softMs=(u32)std::min(soft,usable);
  hardMs=(u32)std::min(hard,usable);
  if(!hardMs)hardMs=1;if(!softMs)softMs=1;
 }
 if(!hasDepth&&!hasNodes&&!hardMs)depth=40;
 auto started=std::chrono::steady_clock::now();
 SearchResult r=engine.search((i32)depth,hardMs,hasNodes?nodes:0,softMs);
 auto elapsed=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-started).count();
 u64 total=r.nodes+r.qnodes;u64 nps=elapsed>0?total*1000/(u64)elapsed:total*1000;
 std::cout<<"info depth "<<r.depth<<" nodes "<<r.nodes<<" qnodes "<<r.qnodes<<" score ";
 if(r.score>28000){int plies=29000-r.score;int mv=(plies+1)/2;std::cout<<"mate "<<(mv<1?1:mv);}
 else if(r.score<-28000){int plies=29000+r.score;int mv=(plies+1)/2;std::cout<<"mate -"<<(mv<1?1:mv);}
 else std::cout<<"cp "<<r.score;
 char move[6];Engine::moveToUci(r.best,move);
 std::cout<<" time "<<elapsed<<" nps "<<nps<<" pv "<<move<<"\n";
 std::cout<<"info string totalNodes "<<total<<" ttHits "<<r.ttHits<<" ttCuts "<<r.ttCuts
          <<" betaCuts "<<r.betaCuts<<" lmr "<<r.lmrReductions<<" lmrResearch "<<r.lmrResearches<<" seeCalls "<<r.seeCalls<<"\n";
 std::cout<<"bestmove "<<move<<"\n"<<std::flush;
}

int main(int argc,char**argv){
 static u8 model[3147288];u8 kpk[24576];
 bool verifyMode=false;std::string explicitModelPath;
 for(int i=1;i<argc;i++){
  if(std::strcmp(argv[i],"--verify")==0)verifyMode=true;
  else explicitModelPath=argv[i];
 }
 const fs::path exePath=executablePath(argc>0?argv[0]:"chelo");
 const fs::path exeDir=exePath.parent_path();
 const std::string exeName=lowerAscii(exePath.stem().string());
 const bool compactPreferred=exeName.find("chelom")!=std::string::npos||exeName=="chelo-uci";
 const char* compactModel="dual-nnue-v38-256.bin";
 const char* flagshipModel="dual-nnue-gm-kb8.bin";
 std::vector<fs::path> modelCandidates;
 if(!explicitModelPath.empty()){
  modelCandidates.emplace_back(fs::path(explicitModelPath));
 }else{
  const char* first=compactPreferred?compactModel:flagshipModel;
  const char* second=compactPreferred?flagshipModel:compactModel;
  // Prefer the model shipped beside the executable, independent of the GUI's working directory.
  modelCandidates.emplace_back(exeDir/"models"/first);
  modelCandidates.emplace_back(exeDir/"models"/second);
  // Retain the historical working-directory lookup as a fallback for custom installations.
  modelCandidates.emplace_back(fs::path("models")/first);
  modelCandidates.emplace_back(fs::path("models")/second);
 }
 u32 modelSize=0;std::string loadedModelPath,lastModelError="no model candidates were available";
 bool modelLoaded=false;
 for(const fs::path& candidate:modelCandidates){
  std::string reason;
  if(tryLoadModel(candidate,model,engine,modelSize,reason)){
   loadedModelPath=candidate.string();modelLoaded=true;break;
  }
  lastModelError=candidate.string()+": "+reason;
 }
 if(!modelLoaded){
  std::cerr<<"Chelo startup error: NNUE model could not be loaded. "<<lastModelError<<"\n"
           <<"Keep the correct models/ directory beside the executable, or pass a valid model path explicitly.\n";
  return 2;
 }
 const fs::path kpkBesideExe=exeDir/"models"/"kpk-wdl.bin";
 if(loadFile(kpkBesideExe,kpk,24576))engine.loadKpk(kpk,24576);
 else if(loadFile(fs::path("models")/"kpk-wdl.bin",kpk,24576))engine.loadKpk(kpk,24576);
 const char* engineName=modelSize==3147288?"Chelo 1.0.1":"CheloM 1.0.1";
 if(verifyMode){
  bool a=engine.setFen(START_FEN);u64 p1=engine.perft(4);
  engine.setFen("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");u64 p2=engine.perft(3);
  bool attack=engine.verifyAttackParity(256),see=engine.verifySeeParity(192),special=engine.verifySpecialTransitions();
  bool acc=modelLoaded&&engine.verifyIncremental(64),hash=engine.verifyHash();
  std::cout<<"nnue_loaded=PASS\nnnue_model_bytes="<<modelSize
           <<"\nnnue_model="<<(modelSize==3147288?"Chelo 1.0 King-Bucket":"CheloM 1.0 Compact")
           <<"\nmodel_file="<<loadedModelPath
           <<"\nstartpos_perft4="<<p1<<"\nkiwipete_perft3="<<p2
           <<"\nattack_parity="<<(attack?"PASS":"FAIL")<<"\nsee_parity="<<(see?"PASS":"FAIL")
           <<"\nspecial_transitions="<<(special?"PASS":"FAIL")<<"\nincremental_nnue="<<(acc?"PASS":"FAIL")
           <<"\nzobrist_roundtrip="<<(hash?"PASS":"FAIL")<<"\n";
  bool ok=a&&p1==197281&&p2==97862&&attack&&see&&special&&acc&&hash;
  std::cout<<(ok?"CHELO_ENGINE_VERIFY_OK":"CHELO_ENGINE_VERIFY_FAILED")<<"\n";return ok?0:2;
 }
 std::string line;
 while(std::getline(std::cin,line)){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  auto t=split(line);if(t.empty())continue;
  if(t[0]=="uci"){
   std::cout<<"id name "<<engineName<<"\nid author Prasanna\n"
            <<"info string NNUE loaded: "<<modelSize<<" bytes from "<<loadedModelPath<<"\n"
            <<"option name Hash type spin default 16 min 1 max 256\n"
            <<"option name Threads type spin default 1 min 1 max 1\n"
            <<"option name Move Overhead type spin default 30 min 0 max 1000\n"
            <<"option name Bond_LoRA type string default\n"
            <<"option name Arena_LoRA type string default\n"
            <<"option name Clear Hash type button\nuciok\n";
  }else if(t[0]=="isready")std::cout<<"readyok\n";
  else if(t[0]=="ucinewgame")engine.newGame();
  else if(t[0]=="setoption"){
   size_t n=line.find("name "),v=line.find(" value ");
   if(n!=std::string::npos){std::string name=line.substr(n+5,(v==std::string::npos?line.size():v)-(n+5));
    if(name=="Clear Hash")engine.clearHash();
    else if(name=="Hash"&&v!=std::string::npos){engine.setHashMb((u32)number(line.substr(v+7),16));}
    else if(name=="Move Overhead"&&v!=std::string::npos){u64 x=number(line.substr(v+7),30);moveOverheadMs=(u32)std::min<u64>(x,1000);}
    else if((name=="Bond_LoRA"||name=="Arena_LoRA")&&v!=std::string::npos){
     const bool arena=name=="Arena_LoRA";u8 adapter[1030];const u32 bytes=arena?1030:517;
     const std::string file=line.substr(v+7);
     if(loadFile(file.c_str(),adapter,bytes))std::cout<<"info string adapter "<<(engine.setAdapter(arena?1:0,adapter,bytes)?"loaded":"rejected")<<"\n";
     else std::cout<<"info string adapter file unavailable\n";
    }
   }
  }else if(t[0]=="position"){
   if(!setPosition(t))std::cout<<"info string invalid position command\n";
  }else if(t[0]=="go")doGo(t);
  else if(t[0]=="perft"&&t.size()>1){int d=(int)number(t[1]);if(d<0||d>8)std::cout<<"info string perft depth must be 0..8\n";else std::cout<<"nodes "<<engine.perft(d)<<"\n";}
  else if(t[0]=="divide"&&t.size()>1){int d=(int)number(t[1]);if(d<1||d>7){std::cout<<"info string divide depth must be 1..7\n";continue;}i32 n=engine.rootMoveCount();u64 total=0;for(i32 i=0;i<n;i++){char mv[6];u64 count=engine.rootPerft(i,d,mv);std::cout<<mv<<": "<<count<<"\n";total+=count;}std::cout<<"nodes "<<total<<"\n";}
  else if(t[0]=="eval")std::cout<<"info string eval cp "<<engine.evaluate()<<"\n";
  else if(t[0]=="verifyincremental"){int n=t.size()>1?(int)number(t[1],64):64;std::cout<<"info string incremental "<<(engine.verifyIncremental(n)?"PASS":"FAIL")<<"\n";}
  else if(t[0]=="see"&&t.size()>1)std::cout<<"info string see "<<t[1]<<" "<<engine.staticExchange(t[1].c_str())<<"\n";
  else if(t[0]=="hashcheck")std::cout<<"info string zobrist "<<(engine.verifyHash()?"PASS":"FAIL")<<"\n";
  else if(t[0]=="hash")std::cout<<"info string hash "<<(unsigned long long)engine.currentHash()<<"\n";
  else if(t[0]=="drawcheck")std::cout<<"info string insufficient_material "<<(engine.drawByInsufficientMaterial()?1:0)<<"\n";
  else if(t[0]=="verifyattack"){int n=t.size()>1?(int)number(t[1],128):128;std::cout<<"info string attack parity "<<(engine.verifyAttackParity(n)?"PASS":"FAIL")<<"\n";}
  else if(t[0]=="verifysee"){int n=t.size()>1?(int)number(t[1],128):128;std::cout<<"info string see parity "<<(engine.verifySeeParity(n)?"PASS":"FAIL")<<"\n";}
  else if(t[0]=="verifyspecial")std::cout<<"info string special transitions "<<(engine.verifySpecialTransitions()?"PASS":"FAIL")<<"\n";
  else if(t[0]=="quit")break;
  std::cout<<std::flush;
 }
 return 0;
}
