#include "seed.h"
static bool v_letter(int32_t v_c){
return v_c==95||(v_c>=65&&v_c<=90)||(v_c>=97&&v_c<=122);
}
static bool v_digit(int32_t v_c){
return v_c>=48&&v_c<=57;
}
static int32_t v_skip(const char *v_s,int32_t v_pos){
__auto_type v_i=v_pos;
__auto_type v_n=seed_bytes(v_s);
while(v_i<v_n){
__auto_type v_c=seed_byte(v_s,v_i);
if(v_c==47&&v_i+1<v_n&&seed_byte(v_s,v_i+1)==47){
while(v_i<v_n&&seed_byte(v_s,v_i)!=10){
v_i+=1;
}
}
else {
if(v_c>32){
return v_i;
}
v_i+=1;
}
}
return v_i;
}
static int32_t v_endword(const char *v_s,int32_t v_pos){
__auto_type v_i=v_pos;
while(v_i<seed_bytes(v_s)&&(v_letter(seed_byte(v_s,v_i))||v_digit(seed_byte(v_s,v_i)))){
v_i+=1;
}
seed_assert(v_i>v_pos);
return v_i;
}
static bool v_same(const char *v_s,const char *v_word){
return seed_bytes(v_s)==seed_bytes(v_word)&&seed_starts_with(v_s,v_word);
}
static int32_t v_layout(const char *v_s,int32_t v_tests){
__auto_type v_addreturn=false;
__auto_type v_i=0;
__auto_type v_indent=0;
__auto_type v_n=seed_bytes(v_s);
while(v_i<v_n){
__auto_type v_first=v_i;
while(v_i<v_n&&seed_byte(v_s,v_i)==32){
v_i+=1;
}
__auto_type v_begin=v_i;
while(v_i<v_n&&seed_byte(v_s,v_i)!=10){
v_i+=1;
}
__auto_type v_end=v_i;
v_i+=1;
while(v_end>v_begin&&seed_byte(v_s,v_end-1)<=32){
v_end-=1;
}
if(v_end==v_begin||seed_byte(v_s,v_begin)==47){
continue;
}
__auto_type v_width=v_begin-v_first;
while(v_indent>v_width){
seed_write("}\n");
v_indent-=4;
}
seed_assert(v_indent==v_width);
OWNER v_line=seed_substring(v_s,v_begin,v_end);
if(seed_starts_with(v_line,"fn main(")){
if(v_tests==0){
break;
}
if(v_same(v_line,"fn main():")){
seed_write("fn main(): i32 {\n");
v_indent+=4;
v_addreturn=true;
continue;
}
}
if(seed_byte(v_s,v_end-1)!=58){
seed_write(v_line);
seed_write(";\n");
continue;
}
v_indent+=4;
v_end-=1;
if(seed_starts_with(v_line,"fn ")){
OWNER v_head=seed_substring(v_s,v_begin,v_end);
seed_write(v_head);
}
else {
if(v_same(v_line,"else:")){
seed_write("else");
}
else {
if(v_same(v_line,"loop:")){
seed_write("while (true)");
}
else {
if(seed_starts_with(v_line,"for ")){
__auto_type v_stop=v_endword(v_s,v_begin+4);
OWNER v_id=seed_substring(v_s,v_begin+4,v_stop);
OWNER v_sep=seed_substring(v_s,v_stop,v_stop+7);
seed_assert(v_same(v_sep," in 0.."));
__auto_type v_at=v_stop+7;
seed_write("mut ");
seed_write(v_id);
seed_write(" = -1; while (");
seed_write(v_id);
seed_write(" + 1 <");
if(seed_byte(v_s,v_at)==61){
seed_write("=");
v_at+=1;
}
OWNER v_limit=seed_substring(v_s,v_at,v_end);
seed_write(v_limit);
seed_write(") { ");
seed_write(v_id);
seed_write(" += 1;\n");
continue;
}
__auto_type v_split=v_endword(v_s,v_begin);
OWNER v_op=seed_substring(v_s,v_begin,v_split);
OWNER v_cond=seed_substring(v_s,v_split,v_end);
if(v_same(v_op,"elif")){
seed_write("else if");
}
else {
seed_assert(v_same(v_op,"if")||v_same(v_op,"while"));
seed_write(v_op);
}
seed_write("(");
seed_write(v_cond);
seed_write(")");
}
}
}
seed_write(" {\n");
}
while(v_indent>0){
if(v_indent==4&&v_addreturn){
seed_write("ret 0;\n");
}
seed_write("}\n");
v_indent-=4;
}
return 0;
}
static bool v_exported(const char *v_name){
return v_same(v_name,"scan")||v_same(v_name,"token_info")||v_same(v_name,"layout")||v_same(v_name,"assemble")||v_same(v_name,"declaration")||v_same(v_name,"binding")||v_same(v_name,"body_step")||v_same(v_name,"match_head")||v_same(v_name,"cycles")||v_same(v_name,"ast_links")||v_same(v_name,"ast_build")||v_same(v_name,"module_visit")||v_same(v_name,"push_slot")||v_same(v_name,"scope_step")||v_same(v_name,"type_order")||v_same(v_name,"postfix")||v_same(v_name,"api")||v_same(v_name,"linear")||v_same(v_name,"ownership")||v_same(v_name,"loan")||v_same(v_name,"overlap")||v_same(v_name,"loan_block")||v_same(v_name,"binary_rule")||v_same(v_name,"plan")||v_same(v_name,"status");
}
static int32_t v_signature(const char *v_s,int32_t v_start,int32_t v_library){
__auto_type v_a=v_skip(v_s,v_start);
__auto_type v_z=v_endword(v_s,v_a);
OWNER v_name=seed_substring(v_s,v_a,v_z);
if(v_library!=0&&v_same(v_name,"main")){
return -1;
}
__auto_type v_i=v_skip(v_s,v_z);
seed_assert(seed_byte(v_s,v_i)==40);
__auto_type v_begin=v_i+1;
while(seed_byte(v_s,v_i)!=41){
v_i+=1;
}
__auto_type v_colon=v_skip(v_s,v_i+1);
seed_assert(seed_byte(v_s,v_colon)==58);
__auto_type v_result=v_skip(v_s,v_colon+1);
__auto_type v_finish=v_endword(v_s,v_result);
OWNER v_kind=seed_substring(v_s,v_result,v_finish);
__auto_type v_public=v_library==1&&v_exported(v_name);
if(!v_public){
seed_write("static ");
}
if(v_same(v_kind,"bool")){
seed_write("bool ");
}
else {
if(v_same(v_kind,"i64")){
seed_write("int64_t ");
}
else {
seed_assert(v_same(v_kind,"i32"));
seed_write("int32_t ");
}
}
if(v_public||v_library==2){
seed_write("bfcore_");
}
else {
seed_write("v_");
}
seed_write(v_name);
seed_write("(");
v_i=v_skip(v_s,v_begin);
while(seed_byte(v_s,v_i)!=41){
__auto_type v_e=v_endword(v_s,v_i);
OWNER v_arg=seed_substring(v_s,v_i,v_e);
__auto_type v_sep=v_skip(v_s,v_e);
seed_assert(seed_byte(v_s,v_sep)==58);
__auto_type v_t=v_skip(v_s,v_sep+1);
if(seed_byte(v_s,v_t)==38){
v_t+=1;
}
if(seed_byte(v_s,v_t)==109){
v_t=v_skip(v_s,v_endword(v_s,v_t));
}
__auto_type v_b=v_endword(v_s,v_t);
OWNER v_ty=seed_substring(v_s,v_t,v_b);
if(v_same(v_ty,"Bytes")){
seed_write("Array ");
}
else {
if(seed_byte(v_s,v_b)==91){
seed_assert(v_same(v_ty,"i32")&&seed_byte(v_s,v_b+1)==93);
v_b+=2;
seed_write("Array ");
}
else {
if(v_same(v_ty,"i32")){
seed_write("int32_t ");
}
else {
if(v_same(v_ty,"i64")){
seed_write("int64_t ");
}
else {
seed_assert(v_same(v_ty,"String")||v_same(v_ty,"str"));
seed_write("const char *");
}
}
}
}
seed_write("v_");
seed_write(v_arg);
v_i=v_skip(v_s,v_b);
if(seed_byte(v_s,v_i)==44){
seed_write(",");
v_i=v_skip(v_s,v_i+1);
}
}
seed_write(")");
return v_finish;
}
static int32_t v_array_literal(const char *v_s,int32_t v_begin){
__auto_type v_i=v_skip(v_s,v_begin);
__auto_type v_first=v_i;
__auto_type v_repeat=-1;
while(seed_byte(v_s,v_i)!=93){
__auto_type v_c=seed_byte(v_s,v_i);
if(v_c==59){
seed_assert(v_repeat<0&&v_i==v_first+1&&seed_byte(v_s,v_first)==48);
v_repeat=v_i+1;
}
else {
seed_assert(v_digit(v_c)||v_c==32||(v_repeat<0&&(v_c==44||v_c==45)));
}
v_i+=1;
}
if(v_repeat<0){
OWNER v_items=seed_substring(v_s,v_first,v_i);
seed_write("seed_values(");
seed_write(v_items);
}
else {
OWNER v_length=seed_substring(v_s,v_repeat,v_i);
seed_write("seed_zeros(");
seed_write(v_length);
}
seed_write(")");
return v_i+1;
}
static int32_t v_emit(const char *v_s,int32_t v_library){
__auto_type v_i=0;
__auto_type v_n=seed_bytes(v_s);
__auto_type v_depth=0;
if(v_library==0){
seed_write("#include \"seed.h\"\n");
}
while(v_i<v_n){
v_i=v_skip(v_s,v_i);
if(v_i==v_n){
break;
}
__auto_type v_c=seed_byte(v_s,v_i);
if(v_letter(v_c)){
__auto_type v_e=v_endword(v_s,v_i);
OWNER v_word=seed_substring(v_s,v_i,v_e);
v_i=v_e;
if(v_same(v_word,"fn")){
seed_assert(v_depth==0);
v_i=v_signature(v_s,v_i,v_library);
if(v_i<0){
break;
}
continue;
}
if(v_same(v_word,"val")||v_same(v_word,"mut")||v_same(v_word,"const")){
__auto_type v_a=v_skip(v_s,v_i);
__auto_type v_end=v_endword(v_s,v_a);
OWNER v_id=seed_substring(v_s,v_a,v_end);
v_i=v_skip(v_s,v_end);
if(seed_byte(v_s,v_i)==58){
__auto_type v_t=v_skip(v_s,v_i+1);
v_i=v_endword(v_s,v_t);
OWNER v_ty=seed_substring(v_s,v_t,v_i);
seed_assert(v_same(v_ty,"String"));
seed_write("OWNER ");
}
else {
seed_write("__auto_type ");
}
seed_write("v_");
seed_write(v_id);
continue;
}
if(v_same(v_word,"else")){
seed_write("else ");
continue;
}
if(v_same(v_word,"ret")){
seed_write("return ");
continue;
}
if(v_same(v_word,"brk")){
seed_write("break");
continue;
}
if(v_same(v_word,"cont")){
seed_write("continue");
continue;
}
if(v_same(v_word,"assert")){
seed_write("seed_assert");
continue;
}
__auto_type v_next=v_skip(v_s,v_i);
if(v_library!=0&&v_next<v_n&&seed_byte(v_s,v_next)==40&&((v_library==1&&v_exported(v_word))||(v_library==2&&(v_same(v_word,"threshold")||v_same(v_word,"growth")||v_same(v_word,"trim"))))){
seed_write("bfcore_");
seed_write(v_word);
continue;
}
if(v_next<v_n&&seed_byte(v_s,v_next)==91){
seed_write("seed_at(v_");
seed_write(v_word);
seed_write(",");
v_i=v_next+1;
continue;
}
if(v_next+2<v_n&&seed_byte(v_s,v_next)==61&&seed_byte(v_s,v_next+1)==61){
__auto_type v_quote=v_skip(v_s,v_next+2);
if(v_quote<v_n&&seed_byte(v_s,v_quote)==34){
v_i=v_quote+1;
while(seed_byte(v_s,v_i)!=34){
v_i+=1;
}
v_i+=1;
OWNER v_lit=seed_substring(v_s,v_quote,v_i);
seed_write("(!strcmp(v_");
seed_write(v_word);
seed_write(",");
seed_write(v_lit);
seed_write("))");
continue;
}
}
if(!(v_same(v_word,"if")||v_same(v_word,"while")||v_same(v_word,"else")||v_same(v_word,"true")||v_same(v_word,"false"))){
seed_write("v_");
}
seed_write(v_word);
continue;
}
if(v_c==91){
v_i=v_array_literal(v_s,v_i+1);
continue;
}
if(v_c==93){
seed_write(")");
v_i+=1;
continue;
}
if(v_c==64){
seed_assert(seed_byte(v_s,v_i+1)==58&&seed_byte(v_s,v_i+2)==58);
__auto_type v_a=v_i+3;
v_i=v_endword(v_s,v_a);
OWNER v_builtin=seed_substring(v_s,v_a,v_i);
seed_write("seed_");
seed_write(v_builtin);
continue;
}
if(v_c==38){
v_i+=1;
if(seed_byte(v_s,v_i)==38){
seed_write("&&");
v_i+=1;
}
else {
if(v_i+3<v_n&&seed_byte(v_s,v_i)==109&&seed_byte(v_s,v_i+1)==117&&seed_byte(v_s,v_i+2)==116&&seed_byte(v_s,v_i+3)==32){
v_i+=4;
}
}
continue;
}
__auto_type v_start=v_i;
v_i+=1;
if(v_c==34){
while(seed_byte(v_s,v_i)!=34){
if(seed_byte(v_s,v_i)==92){
v_i+=1;
}
v_i+=1;
}
v_i+=1;
}
else {
if(v_c==123){
v_depth+=1;
}
if(v_c==125){
v_depth-=1;
seed_assert(v_depth>=0);
}
seed_assert(v_digit(v_c)||v_c==33||v_c==124||v_c==123||v_c==125||(v_c>=40&&v_c<=47)||(v_c>=59&&v_c<=62)||v_c==37);
}
OWNER v_piece=seed_substring(v_s,v_start,v_i);
seed_write(v_piece);
if(v_c==59||v_c==123||v_c==125){
seed_write("\n");
}
}
seed_assert(v_depth==0);
return 0;
}
static int32_t v_main(){
OWNER v_path=seed_argument(0,"compiler/seed.bfster");
OWNER v_source=seed_read_file(v_path);
OWNER v_mode=seed_argument(1,"emit");
if(v_same(v_mode,"layout")){
return v_layout(v_source,0);
}
if(v_same(v_mode,"program")){
return v_layout(v_source,1);
}
if(v_same(v_mode,"library")){
return v_emit(v_source,1);
}
if(v_same(v_mode,"policy")){
return v_emit(v_source,2);
}
seed_assert(v_same(v_mode,"emit"));
return v_emit(v_source,0);
}
