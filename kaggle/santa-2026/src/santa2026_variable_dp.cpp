#include <bits/stdc++.h>
using namespace std; using U=uint64_t;
constexpr int N=5000000;
uint8_t d[N+1], bs[N+1]; U lim[32];
int lb(U t){return lower_bound(lim,lim+32,t)-lim;}
struct Entry{uint8_t low=0,hi=100,b=0;};
struct Search{
 unordered_map<U,Entry> memo; uint64_t visits=0;
 bool can(U t,int k){
  ++visits;
  if(t<=N)return d[t]<=k;
  if(k<lb(t))return false;
  auto it=memo.find(t);
  if(it!=memo.end()){if(k<it->second.low)return false;if(k>=it->second.hi)return true;}
  for(int pass=0;pass<2;pass++)for(U b=46;b>=2;b--){
   U q=t/b; bool r=t%b!=0; if(r!=pass)continue;
   if(can(q,k-1-r)){auto &e=memo[t];if(k<e.hi){e.hi=k;e.b=b;}return true;}
  }
  auto &e=memo[t];e.low=max<int>(e.low,k+1);return false;
 }
 int dp(U t){if(t<=N)return d[t];for(int k=lb(t);;k++)if(can(t,k))return k;}
 int factor(U t){if(t<=N)return bs[t];dp(t);return memo.at(t).b;}
};
struct Puzzle{string id; vector<U> starts,targets;U limit;};
string solve(const Puzzle &p){
 auto begin=chrono::steady_clock::now();Search s;
 array<U,48> regs{};copy(p.starts.begin(),p.starts.end(),regs.begin());
 set<U> remaining(p.targets.begin(),p.targets.end());for(auto x:p.starts)remaining.erase(x);
 vector<array<int,4>> program;
 auto emit=[&](int op,int a,int b,int dst){U x=regs[a],y=regs[b],z=0;assert(x&&y);if(op==0){assert(y<=p.limit&&x<=p.limit-y);z=x+y;}else if(op==1){assert(x<=p.limit/y);z=x*y;}else{assert(x%y==0);z=x/y;}assert(z>=1&&z<=p.limit);regs[dst]=z;remaining.erase(z);program.push_back({op,a,b,dst});};
 int setup=0, solved=0, cost=0;size_t max_new=0;uint64_t max_visits=0;
 if(!remaining.empty()){
  emit(2,0,0,0);
  int C=min<U>(46,p.limit);
  for(int c=2;c<=C&&!remaining.empty();++c)emit(0,c-2,0,c-1);
  setup=program.size();
  function<int(U)> build=[&](U t)->int{
   if(t<=46)return int(t)-1;
   int b=s.factor(t);assert(b>=2&&b<=46);int a=build(t/b);
   emit(1,a,b-1,47);if(t%b)emit(0,47,int(t%b)-1,47);return 47;
  };
  for(U t:p.targets)if(remaining.count(t)){
   size_t before=s.memo.size();auto v=s.visits;int n=s.dp(t);auto start=program.size();build(t);assert(program.size()-start==size_t(n));assert(!remaining.count(t));++solved;cost+=n;max_new=max(max_new,s.memo.size()-before);max_visits=max(max_visits,s.visits-v);
  }
 }
 assert(remaining.empty()&&program.size()<=4096);
 ostringstream o;o<<"{\"id\":\""<<p.id<<"\",\"states\":"<<s.memo.size()<<",\"visits\":"<<s.visits<<",\"max_new_states\":"<<max_new<<",\"max_target_visits\":"<<max_visits<<",\"seconds\":"<<chrono::duration<double>(chrono::steady_clock::now()-begin).count()<<",\"setup\":"<<setup<<",\"targets_built\":"<<solved<<",\"cost\":"<<cost<<",\"program\":[";
 const char* names[]={"+","*","/"};for(size_t i=0;i<program.size();i++){if(i)o<<',';auto [op,a,b,c]=program[i];o<<"[\""<<names[op]<<"\","<<a<<','<<b<<','<<c<<']';}o<<"]}";return o.str();
}
int main(int argc,char**argv){
 auto st=chrono::steady_clock::now();lim[0]=46;for(int i=1;i<32;i++)lim[i]=lim[i-1]>UINT64_MAX/46?UINT64_MAX:lim[i-1]*46;
 for(int t=47;t<=N;t++){int a=100,best=0;for(int b=46;b>=2;b--){int x=d[t/b]+1+(t%b!=0);if(x<a)a=x,best=b;}d[t]=a;bs[t]=best;}
 cerr<<"table seconds "<<chrono::duration<double>(chrono::steady_clock::now()-st).count()<<endl;
 int n;cin>>n;vector<Puzzle> p(n);for(auto &x:p){int a,b;cin>>x.id>>a>>b>>x.limit;x.starts.resize(a);x.targets.resize(b);for(auto &z:x.starts)cin>>z;for(auto &z:x.targets)cin>>z;sort(x.targets.begin(),x.targets.end());}
 atomic<int> next{0},done{0};mutex output;int threads=argc>1?atoi(argv[1]):4;vector<thread> pool;for(int i=0;i<threads;i++)pool.emplace_back([&]{for(;;){int j=next++;if(j>=n)return;auto line=solve(p[j]);lock_guard<mutex> guard(output);cout<<line<<'\n'<<flush;if(++done%25==0)cerr<<"done "<<done<<"/"<<n<<" seconds "<<chrono::duration<double>(chrono::steady_clock::now()-st).count()<<endl;}});for(auto &t:pool)t.join();
}
