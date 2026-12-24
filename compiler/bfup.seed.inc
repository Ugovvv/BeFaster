int32_t bfcore_plan(const char *v_cmd,int32_t v_argc,Array v_steps){
__auto_type v_download=1;
__auto_type v_activate=2;
__auto_type v_execute=3;
__auto_type v_path=4;
__auto_type v_verify=5;
__auto_type v_i=-1;
while(v_i+1<seed_count(v_steps)){
v_i+=1;
seed_at(v_steps,v_i)=0;
}
if((!strcmp(v_cmd,"help"))||(!strcmp(v_cmd,"-h"))||(!strcmp(v_cmd,"--help"))){
return 0;
}
if((!strcmp(v_cmd,"list"))&&v_argc==1){
return 1;
}
if((!strcmp(v_cmd,"install"))&&(v_argc==1||v_argc==2)){
seed_at(v_steps,0)=v_download;
seed_at(v_steps,1)=v_activate;
if(v_argc==1){
return 2;
}
return 3;
}
if((!strcmp(v_cmd,"fetch"))&&v_argc==2){
seed_at(v_steps,0)=v_download;
seed_at(v_steps,1)=v_verify;
return 3;
}
if((!strcmp(v_cmd,"rollback"))&&v_argc==1){
seed_at(v_steps,0)=v_activate;
return 5;
}
if((!strcmp(v_cmd,"use"))&&v_argc==2){
seed_at(v_steps,0)=v_activate;
return 3;
}
if((!strcmp(v_cmd,"run"))){
seed_at(v_steps,0)=v_execute;
return 4;
}
if((!strcmp(v_cmd,"path"))&&v_argc==1){
seed_at(v_steps,0)=v_path;
return 4;
}
if((!strcmp(v_cmd,"verify"))&&v_argc==1){
seed_at(v_steps,0)=v_verify;
return 4;
}
return -1;
}
int32_t bfcore_status(int32_t v_active,int32_t v_installed){
if(v_active==1&&v_installed==0){
return 3;
}
return v_active+v_installed;
}
