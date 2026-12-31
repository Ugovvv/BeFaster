static bool v_letter(int32_t v_c){
return v_c==95||(v_c>=65&&v_c<=90)||(v_c>=97&&v_c<=122);
}
static bool v_decimal(int32_t v_c){
return v_c>=48&&v_c<=57;
}
static bool v_digit(int32_t v_c,int32_t v_base){
if(v_decimal(v_c)){
return v_c-48<v_base;
}
return v_base==16&&((v_c>=65&&v_c<=70)||(v_c>=97&&v_c<=102));
}
static int32_t v_digits(Array v_s,int32_t v_start,int32_t v_base){
__auto_type v_ok=false;
__auto_type v_i=v_start;
while(v_i<seed_length(v_s)){
if(v_digit(seed_octet(v_s,v_i),v_base)){
v_ok=true;
}
else if(seed_octet(v_s,v_i)==95&&v_ok){
v_ok=false;
}
else {
break;
}
v_i+=1;
}
if(!v_ok){
return -v_i-1;
}
return v_i;
}
static bool v_pair(int32_t v_a,int32_t v_b){
if(v_a==v_b){
return v_a==58||v_a==60||v_a==46||v_a==61||v_a==38||v_a==124;
}
return v_b==61&&(v_a==33||v_a==60||v_a==62||v_a==43||v_a==45||v_a==42||v_a==47||v_a==37);
}
static int32_t v_hex4(Array v_s,int32_t v_pos,int32_t v_end){
if(v_end-v_pos<4){
return -1;
}
__auto_type v_v=0;
__auto_type v_j=-1;
while(v_j+1<4){
v_j+=1;
__auto_type v_i=v_pos+v_j;
__auto_type v_c=seed_octet(v_s,v_i);
if(v_decimal(v_c)){
v_v=v_v*16+v_c-48;
}
else if(v_c>=65&&v_c<=70){
v_v=v_v*16+v_c-55;
}
else if(v_c>=97&&v_c<=102){
v_v=v_v*16+v_c-87;
}
else {
return -1;
}
}
return v_v;
}
static int32_t v_validate_literal(Array v_s,int32_t v_pos,int32_t v_end){
__auto_type v_i=v_pos;
__auto_type v_result=0;
while(v_i<v_end){
__auto_type v_c=seed_octet(v_s,v_i);
v_i+=1;
if(v_c==0){
v_result=-7;
continue;
}
if(v_c<32){
return -6;
}
if(v_c!=92){
continue;
}
if(v_i==v_end){
return -6;
}
__auto_type v_t=seed_octet(v_s,v_i);
v_i+=1;
if(v_t==117){
__auto_type v_code=v_hex4(v_s,v_i,v_end);
v_i+=4;
if(v_code<0||(v_code>=56320&&v_code<=57343)){
return -6;
}
if(v_code==0){
v_result=-7;
}
if(v_code>=55296&&v_code<=56319){
if(v_end-v_i<6||seed_octet(v_s,v_i)!=92||seed_octet(v_s,v_i+1)!=117){
return -6;
}
__auto_type v_tail=v_hex4(v_s,v_i+2,v_end);
if(v_tail<56320||v_tail>57343){
return -6;
}
v_i+=6;
}
}
else if(!(v_t==34||v_t==47||v_t==92||v_t==98||v_t==102||v_t==110||v_t==114||v_t==116)){
return -6;
}
}
return v_result;
}
int32_t bfcore_scan(Array v_s,Array v_out){
__auto_type v_n=seed_length(v_s);
__auto_type v_i=0;
__auto_type v_k=0;
while(v_i<v_n){
__auto_type v_start=v_i;
__auto_type v_c=seed_octet(v_s,v_i);
v_i+=1;
__auto_type v_next=-1;
if(v_i<v_n){
v_next=seed_octet(v_s,v_i);
}
if(v_c==32||v_c==9||v_c==10||v_c==12||v_c==13){
continue;
}
if(v_c==47&&v_next==47){
while(v_i<v_n&&seed_octet(v_s,v_i)!=10){
v_i+=1;
}
continue;
}
if(v_c==47&&v_next==42){
v_i+=1;
while(v_i+1<v_n&&!(seed_octet(v_s,v_i)==42&&seed_octet(v_s,v_i+1)==47)){
v_i+=1;
}
if(v_i+1>=v_n){
seed_at(v_out,0)=v_start;
return -1;
}
v_i+=2;
continue;
}
if(v_letter(v_c)){
while(v_i<v_n&&(v_letter(seed_octet(v_s,v_i))||v_decimal(seed_octet(v_s,v_i)))){
v_i+=1;
}
}
else if(v_decimal(v_c)){
__auto_type v_base=10;
if(v_c==48){
if(v_next==120){
v_base=16;
}
else if(v_next==98){
v_base=2;
}
else if(v_next==111){
v_base=8;
}
}
if(v_base!=10){
v_i=v_digits(v_s,v_i+1,v_base);
if(v_i>=0&&v_i<v_n&&(v_decimal(seed_octet(v_s,v_i))||(v_letter(seed_octet(v_s,v_i))&&seed_octet(v_s,v_i)!=95))){
seed_at(v_out,0)=v_i;
return -2;
}
}
else {
v_i=v_digits(v_s,v_start,10);
if(v_i>=0&&v_i+1<v_n&&seed_octet(v_s,v_i)==46&&v_decimal(seed_octet(v_s,v_i+1))){
v_i=v_digits(v_s,v_i+1,10);
}
if(v_i>=0&&v_i<v_n&&(seed_octet(v_s,v_i)==69||seed_octet(v_s,v_i)==101)){
v_i+=1;
if(v_i<v_n&&(seed_octet(v_s,v_i)==43||seed_octet(v_s,v_i)==45)){
v_i+=1;
}
v_i=v_digits(v_s,v_i,10);
}
}
if(v_i<0){
seed_at(v_out,0)=-v_i-1;
return -3;
}
}
else if(v_c==34){
__auto_type v_escaped=false;
__auto_type v_special=false;
while(true){
if(v_i>=v_n||seed_octet(v_s,v_i)==10||seed_octet(v_s,v_i)==13){
seed_at(v_out,0)=v_start;
return -4;
}
__auto_type v_ch=seed_octet(v_s,v_i);
v_i+=1;
if(!v_escaped&&v_ch==34){
break;
}
if(v_ch==92||v_ch<32){
v_special=true;
}
v_escaped=!v_escaped&&v_ch==92;
}
if(v_special){
__auto_type v_err=v_validate_literal(v_s,v_start+1,v_i-1);
if(v_err<0){
seed_at(v_out,0)=v_start;
seed_at(v_out,1)=v_i;
return v_err;
}
}
}
else if(v_pair(v_c,v_next)){
v_i+=1;
if(v_c==46&&v_i<v_n&&seed_octet(v_s,v_i)==61){
v_i+=1;
}
}
else if(!(v_c==64||v_c==38||v_c==40||v_c==41||v_c==91||v_c==93||v_c==123||v_c==125||v_c==43||v_c==45||v_c==42||v_c==47||v_c==37||v_c==60||v_c==62||v_c==61||v_c==33||v_c==44||v_c==58||v_c==59||v_c==46)){
seed_at(v_out,0)=v_start;
return -5;
}
seed_at(v_out,v_k)=v_start;
seed_at(v_out,v_k+1)=v_i;
v_k+=2;
}
return v_k;
}
int32_t bfcore_token_info(Array v_s,Array v_spans,Array v_info){
__auto_type v_end=0;
__auto_type v_suites=0;
__auto_type v_i=-1;
while(v_i+1<seed_count(v_info)/2){
v_i+=1;
__auto_type v_p=v_i*2;
__auto_type v_kind=0;
__auto_type v_pos=seed_length(v_s);
if(v_p<seed_count(v_spans)){
v_pos=seed_at(v_spans,v_p);
v_kind=7;
if(seed_at(v_spans,v_p+1)==v_pos+1){
__auto_type v_c=seed_octet(v_s,v_pos);
if(v_c==58){
v_kind=1;
v_suites+=1;
}
else if(v_c==123){
v_kind=2;
}
else if(v_c==125){
v_kind=3;
}
else if(v_c==59){
v_kind=4;
}
else if(v_c==40||v_c==91){
v_kind=5;
}
else if(v_c==41||v_c==93){
v_kind=6;
}
}
}
__auto_type v_start=-1;
if(v_end==0){
v_start=0;
}
__auto_type v_j=v_pos;
while(v_j>v_end){
v_j-=1;
if(seed_octet(v_s,v_j)==10){
v_start=v_j+1;
break;
}
}
__auto_type v_width=-1;
if(v_start>=0){
v_width=0;
while(v_start<v_pos){
__auto_type v_c=seed_octet(v_s,v_start);
if(v_c==32){
v_width+=1;
}
else if(v_c==9){
if(v_width>2147483643){
return -1;
}
v_width+=4;
}
else {
break;
}
v_start+=1;
}
}
if(v_kind==0){
v_width=0;
}
else {
v_end=seed_at(v_spans,v_p+1);
}
seed_at(v_info,v_p)=v_kind;
seed_at(v_info,v_p+1)=v_width;
}
return v_suites;
}
static bool v_propagate(Array v_states,int32_t v_dst,int32_t v_value){
if(v_dst>=0&&(seed_at(v_states,v_dst)==0||seed_at(v_states,v_dst)>v_value)){
seed_at(v_states,v_dst)=v_value;
return true;
}
return false;
}
int32_t bfcore_linear(Array v_ops,Array v_moved){
__auto_type v_i=0;
while(v_i<seed_count(v_ops)){
__auto_type v_op=seed_at(v_ops,v_i);
__auto_type v_slot=seed_at(v_ops,v_i+1);
if(v_slot>=0){
if((v_op==2||v_op==3)&&seed_at(v_moved,v_slot)==1){
return v_i;
}
if(v_op==2||v_op==4){
seed_at(v_moved,v_slot)=1;
}
else if(v_op==1){
seed_at(v_moved,v_slot)=0;
}
}
if(v_op==2&&seed_at(v_ops,v_i+2)>=0){
seed_at(v_moved,seed_at(v_ops,v_i+2))=0;
}
v_i+=4;
}
return -1;
}
int32_t bfcore_ownership(Array v_cfg,Array v_ops,Array v_states,int32_t v_id,int32_t v_initial){
__auto_type v_n=seed_count(v_states);
__auto_type v_b=-1;
while(v_b+1<v_n){
v_b+=1;
seed_at(v_states,v_b)=0;
}
seed_at(v_states,0)=v_initial;
__auto_type v_changed=true;
while(v_changed){
v_changed=false;
__auto_type v_b=-1;
while(v_b+1<v_n){
v_b+=1;
__auto_type v_state=seed_at(v_states,v_b);
if(v_state==0){
continue;
}
__auto_type v_p=v_b*4;
__auto_type v_i=seed_at(v_cfg,v_p);
while(v_i<seed_at(v_cfg,v_p+1)){
__auto_type v_op=seed_at(v_ops,v_i);
if(seed_at(v_ops,v_i+1)==v_id){
if((v_op==2||v_op==3)&&v_state==1){
return seed_at(v_ops,v_i+3);
}
if(v_op==1){
v_state=2;
}
else if(v_op==2||v_op==4){
v_state=1;
}
}
if(v_op==2&&seed_at(v_ops,v_i+2)==v_id){
v_state=2;
}
v_i+=4;
}
if(v_propagate(v_states,seed_at(v_cfg,v_p+2),v_state)){
v_changed=true;
}
if(v_propagate(v_states,seed_at(v_cfg,v_p+3),v_state)){
v_changed=true;
}
}
}
return -1;
}
int32_t bfcore_overlap(Array v_a,int32_t v_start,Array v_b,int32_t v_offset){
__auto_type v_x=seed_at(v_a,v_start);
__auto_type v_y=seed_at(v_b,v_offset);
if(v_x==0||v_y==0){
return 1;
}
if(v_x==-1&&v_y==-1){
if(seed_at(v_a,v_start+1)==seed_at(v_a,v_start+2)||seed_at(v_b,v_offset+1)==seed_at(v_b,v_offset+2)){
return 0;
}
if(seed_at(v_a,v_start+2)<=seed_at(v_b,v_offset+1)||seed_at(v_b,v_offset+2)<=seed_at(v_a,v_start+1)){
return 0;
}
return 1;
}
if(v_x<0||v_y<0){
return 1;
}
__auto_type v_i=1;
while(v_i<=v_x&&v_i<=v_y){
if(seed_at(v_a,v_start+v_i)!=seed_at(v_b,v_offset+v_i)){
return 0;
}
v_i+=1;
}
return 1;
}
int32_t bfcore_loan_block(Array v_events,Array v_areas,Array v_slots,Array v_bad){
__auto_type v_i=seed_count(v_events);
while(v_i>0){
v_i-=4;
__auto_type v_id=seed_at(v_events,v_i+1);
__auto_type v_root=seed_at(v_slots,v_id+3);
__auto_type v_prev=seed_at(v_slots,v_id+1);
if(seed_at(v_events,v_i)==5){
if(v_prev!=-2){
__auto_type v_after=seed_at(v_slots,v_id+2);
if(v_prev==-1){
seed_at(v_slots,v_root)=v_after;
}
else {
seed_at(v_slots,v_prev+2)=v_after;
}
if(v_after>=0){
seed_at(v_slots,v_after+1)=v_prev;
}
seed_at(v_slots,v_id+1)=-2;
}
continue;
}
if(v_root>=0&&v_prev==-2){
__auto_type v_head=seed_at(v_slots,v_root);
seed_at(v_slots,v_id+1)=-1;
seed_at(v_slots,v_id+2)=v_head;
if(v_head>=0){
seed_at(v_slots,v_head+1)=v_id;
}
seed_at(v_slots,v_root)=v_id;
}
__auto_type v_key=seed_at(v_events,v_i+2);
__auto_type v_write=v_key<0;
if(v_write){
v_key=-v_key-1;
}
__auto_type v_link=seed_at(v_slots,v_id);
while(v_link>=0){
__auto_type v_area=seed_at(v_slots,v_link+4);
__auto_type v_unique=v_area<0;
if(v_unique){
v_area=-v_area-1;
}
if((v_unique||v_write)&&bfcore_overlap(v_areas,v_area,v_areas,v_key)==1){
seed_at(v_bad,0)=seed_at(v_slots,v_link+5);
return seed_at(v_events,v_i+3);
}
v_link=seed_at(v_slots,v_link+2);
}
}
return -1;
}
int32_t bfcore_loan(Array v_cfg,Array v_ops,Array v_states,int32_t v_alias,int32_t v_owner,int32_t v_exclusive,Array v_areas,Array v_region){
__auto_type v_n=seed_count(v_states);
__auto_type v_changed=true;
while(v_changed){
v_changed=false;
__auto_type v_offset=-1;
while(v_offset+1<v_n){
v_offset+=1;
__auto_type v_b=v_n-v_offset-1;
if(seed_at(v_states,v_b)==0){
continue;
}
__auto_type v_p=v_b*4;
__auto_type v_x=seed_at(v_cfg,v_p+2);
__auto_type v_y=seed_at(v_cfg,v_p+3);
__auto_type v_active=(v_x>=0&&seed_at(v_states,v_x)==2)||(v_y>=0&&seed_at(v_states,v_y)==2);
__auto_type v_i=seed_at(v_cfg,v_p+1);
while(v_i>seed_at(v_cfg,v_p)){
v_i-=4;
__auto_type v_op=seed_at(v_ops,v_i);
__auto_type v_id=seed_at(v_ops,v_i+1);
if(v_op==5&&v_id==v_alias){
v_active=false;
}
else if(v_op==6){
if(v_id==v_alias){
v_active=true;
}
else if(v_active&&v_id==v_owner){
__auto_type v_key=seed_at(v_ops,v_i+2);
__auto_type v_write=v_key<0;
if(v_write){
v_key=-v_key-1;
}
if((v_exclusive==1||v_write)&&bfcore_overlap(v_region,0,v_areas,v_key)==1){
return seed_at(v_ops,v_i+3);
}
}
}
}
if(v_active&&seed_at(v_states,v_b)!=2){
seed_at(v_states,v_b)=2;
v_changed=true;
}
}
}
return -1;
}
int32_t bfcore_binary_rule(const char *v_op,int32_t v_kind){
if((!strcmp(v_op,"=="))||(!strcmp(v_op,"!="))){
if(v_kind!=5){
return 1;
}
}
else if((!strcmp(v_op,"&&"))||(!strcmp(v_op,"||"))){
if(v_kind==3){
return 1;
}
}
else if(v_kind==1||v_kind==2){
if((!strcmp(v_op,"<"))||(!strcmp(v_op,">"))||(!strcmp(v_op,"<="))||(!strcmp(v_op,">="))){
return 1;
}
if((!strcmp(v_op,"+"))||(!strcmp(v_op,"-"))||(!strcmp(v_op,"*"))||(!strcmp(v_op,"/"))||((!strcmp(v_op,"%"))&&v_kind==1)){
return 2;
}
}
return 0;
}
int32_t bfcore_postfix(Array v_powers,Array v_output){
__auto_type v_n=seed_count(v_powers);
__auto_type v_limit=seed_count(v_output);
__auto_type v_top=v_limit;
__auto_type v_k=0;
__auto_type v_i=-1;
while(v_i+1<=v_n){
v_i+=1;
seed_at(v_output,v_k)=v_i;
v_k+=1;
while(v_top<v_limit){
__auto_type v_prev=seed_at(v_output,v_top);
if(v_i<v_n&&seed_at(v_powers,v_prev)<seed_at(v_powers,v_i)){
break;
}
seed_at(v_output,v_k)=-v_prev-1;
v_k+=1;
v_top+=1;
}
if(v_i<v_n){
v_top-=1;
seed_at(v_output,v_top)=v_i;
}
}
return v_k;
}
int32_t bfcore_layout(Array v_tokens,Array v_events,Array v_stack){
__auto_type v_eof=0;
__auto_type v_colon=1;
__auto_type v_open=2;
__auto_type v_close=3;
__auto_type v_semicolon=4;
__auto_type v_left=5;
__auto_type v_right=6;
__auto_type v_parens=0;
__auto_type v_braces=0;
__auto_type v_indent=0;
__auto_type v_top=0;
__auto_type v_prev=v_eof;
__auto_type v_i=-1;
while(v_i+1<seed_count(v_events)){
v_i+=1;
__auto_type v_kind=seed_at(v_tokens,2*v_i);
__auto_type v_spaces=seed_at(v_tokens,2*v_i+1);
__auto_type v_event=0;
if(v_spaces>=0&&v_parens==0){
if(v_prev==v_colon){
if(v_kind==v_eof||v_spaces<=v_indent){
seed_at(v_events,0)=v_i;
return 1;
}
seed_at(v_stack,v_top)=v_braces;
seed_at(v_stack,v_top+1)=v_indent;
seed_at(v_stack,v_top+2)=v_spaces;
v_top+=3;
v_event=-1;
}
else {
if(v_prev!=v_eof&&v_prev!=v_open&&v_prev!=v_close&&v_prev!=v_semicolon&&v_kind!=v_open){
v_event=1;
}
while(v_top>0&&seed_at(v_stack,v_top-3)==v_braces){
if(v_kind!=v_eof&&v_spaces>=seed_at(v_stack,v_top-1)){
break;
}
if(v_kind!=v_eof&&v_spaces>seed_at(v_stack,v_top-2)){
seed_at(v_events,0)=v_i;
return 2;
}
v_top-=3;
v_event+=2;
}
if(v_kind!=v_eof){
__auto_type v_same=v_top>0&&seed_at(v_stack,v_top-3)==v_braces;
if((v_same&&seed_at(v_stack,v_top-1)!=v_spaces)||(!v_same&&v_braces==0&&v_spaces!=0)){
seed_at(v_events,0)=v_i;
return 3;
}
}
}
v_indent=v_spaces;
}
if(v_kind==v_left){
v_parens+=1;
}
else if(v_kind==v_right&&v_parens>0){
v_parens-=1;
}
else if(v_kind==v_open){
v_braces+=1;
}
else if(v_kind==v_close){
if(v_top>0&&seed_at(v_stack,v_top-3)==v_braces){
seed_at(v_events,0)=v_i;
return 4;
}
if(v_braces>0){
v_braces-=1;
}
}
seed_at(v_events,v_i)=v_event;
v_prev=v_kind;
}
return 0;
}
int32_t bfcore_assemble(Array v_spans,Array v_events,int32_t v_size,Array v_stream){
__auto_type v_k=0;
__auto_type v_i=-1;
while(v_i+1<seed_count(v_events)){
v_i+=1;
__auto_type v_event=seed_at(v_events,v_i);
__auto_type v_pos=v_size;
__auto_type v_end=v_size;
if(v_i*2<seed_count(v_spans)){
v_pos=seed_at(v_spans,2*v_i);
v_end=seed_at(v_spans,2*v_i+1);
}
if(v_event<0){
seed_at(v_stream,v_k-1)=-1;
}
else {
if(v_event%2==1){
seed_at(v_stream,v_k)=seed_at(v_spans,v_i*2-1);
seed_at(v_stream,v_k+1)=-2;
v_k+=2;
}
__auto_type v_closing=v_event/2;
while(v_closing>0){
seed_at(v_stream,v_k)=v_pos;
seed_at(v_stream,v_k+1)=-3;
v_k+=2;
v_closing-=1;
}
}
seed_at(v_stream,v_k)=v_pos;
seed_at(v_stream,v_k+1)=v_end;
v_k+=2;
}
return v_k;
}
int32_t bfcore_type_order(Array v_nodes,Array v_edges,Array v_order){
__auto_type v_n=seed_count(v_order);
__auto_type v_tail=0;
__auto_type v_i=-1;
while(v_i+1<v_n){
v_i+=1;
__auto_type v_p=v_i*4;
if(seed_at(v_nodes,v_p)>65536){
seed_at(v_order,0)=v_i;
return -1;
}
if(seed_at(v_nodes,v_p+1)==0){
seed_at(v_order,v_tail)=v_i;
v_tail+=1;
}
}
__auto_type v_head=0;
while(v_head<v_tail){
__auto_type v_p=seed_at(v_order,v_head)*4;
v_head+=1;
__auto_type v_e=seed_at(v_nodes,v_p+2);
while(v_e>=0){
__auto_type v_parent=seed_at(v_edges,v_e);
__auto_type v_q=v_parent*4;
if(seed_at(v_nodes,v_q)>65536-seed_at(v_nodes,v_p)){
seed_at(v_order,0)=v_parent;
return -1;
}
seed_at(v_nodes,v_q)+=seed_at(v_nodes,v_p);
if(seed_at(v_nodes,v_q+3)<=seed_at(v_nodes,v_p+3)){
seed_at(v_nodes,v_q+3)=seed_at(v_nodes,v_p+3)+1;
}
if(seed_at(v_nodes,v_q+3)>64){
seed_at(v_order,0)=v_parent;
return -3;
}
seed_at(v_nodes,v_q+1)-=1;
if(seed_at(v_nodes,v_q+1)==0){
seed_at(v_order,v_tail)=v_parent;
v_tail+=1;
}
v_e=seed_at(v_edges,v_e+1);
}
}
if(v_tail<v_n){
__auto_type v_i=-1;
while(v_i+1<v_n){
v_i+=1;
if(seed_at(v_nodes,v_i*4+1)>0){
seed_at(v_order,0)=v_i;
return -2;
}
}
}
return 0;
}
int32_t bfcore_declaration(Array v_tokens,int32_t v_mode,Array v_rows){
__auto_type v_open=4;
__auto_type v_close=5;
if(v_mode!=0){
v_open=6;
v_close=7;
}
seed_at(v_rows,0)=0;
seed_at(v_rows,1)=-1;
if(seed_at(v_tokens,0)!=1&&seed_at(v_tokens,0)!=2){
return -1;
}
seed_at(v_rows,0)=1;
if(seed_at(v_tokens,1)!=v_open){
return -v_open;
}
__auto_type v_i=2;
__auto_type v_n=2;
while(seed_at(v_tokens,v_i)!=v_close){
seed_at(v_rows,0)=v_i;
if(seed_at(v_tokens,v_i)!=1&&seed_at(v_tokens,v_i)!=2){
return -1;
}
seed_at(v_rows,v_n)=v_i;
v_i+=1;
seed_at(v_rows,v_n+1)=-1;
seed_at(v_rows,v_n+2)=-1;
if(v_mode!=2||seed_at(v_tokens,v_i)==4){
seed_at(v_rows,0)=v_i;
if(v_mode!=2&&seed_at(v_tokens,v_i)!=8){
return -8;
}
v_i+=1;
seed_at(v_rows,v_n+1)=v_i;
if(v_mode==0&&seed_at(v_tokens,v_i)==11){
v_i+=1;
if(seed_at(v_tokens,v_i)==3){
v_i+=1;
}
}
seed_at(v_rows,0)=v_i;
if(seed_at(v_tokens,v_i)!=1&&seed_at(v_tokens,v_i)!=2){
return -1;
}
__auto_type v_vec=seed_at(v_tokens,v_i)==2;
v_i+=1;
if(v_mode==0&&v_vec&&seed_at(v_tokens,v_i)==14){
v_i+=1;
seed_at(v_rows,0)=v_i;
if(seed_at(v_tokens,v_i)!=1&&seed_at(v_tokens,v_i)!=2){
return -1;
}
v_i+=1;
seed_at(v_rows,0)=v_i;
if(seed_at(v_tokens,v_i)!=15){
return -15;
}
v_i+=1;
}
if(v_mode==0&&seed_at(v_tokens,v_i)==12){
v_i+=1;
seed_at(v_rows,0)=v_i;
if(seed_at(v_tokens,v_i)!=13){
return -13;
}
v_i+=1;
}
seed_at(v_rows,v_n+2)=v_i;
if(v_mode==2){
seed_at(v_rows,0)=v_i;
if(seed_at(v_tokens,v_i)!=5){
return -5;
}
v_i+=1;
}
}
v_n+=3;
if(seed_at(v_tokens,v_i)!=9&&!(v_mode!=0&&seed_at(v_tokens,v_i)==10)){
break;
}
v_i+=1;
if(v_mode!=0&&seed_at(v_tokens,v_i)==10){
v_i+=1;
}
}
seed_at(v_rows,0)=v_i;
if(seed_at(v_tokens,v_i)!=v_close){
return -v_close;
}
v_i+=1;
if(v_mode==0&&seed_at(v_tokens,v_i)==8){
v_i+=1;
seed_at(v_rows,0)=v_i;
if(seed_at(v_tokens,v_i)!=1&&seed_at(v_tokens,v_i)!=2){
return -1;
}
seed_at(v_rows,1)=v_i;
v_i+=1;
}
seed_at(v_rows,0)=v_i;
return v_n;
}
int32_t bfcore_api(Array v_s,Array v_spans,Array v_rows){
__auto_type v_i=0;
__auto_type v_n=0;
__auto_type v_braces=0;
while(v_i<seed_count(v_spans)){
__auto_type v_a=seed_at(v_spans,v_i);
__auto_type v_z=seed_at(v_spans,v_i+1);
__auto_type v_c=seed_octet(v_s,v_a);
if(v_c==123){
v_braces+=1;
}
else if(v_c==125){
v_braces-=1;
}
__auto_type v_kind=0;
if(v_braces==0){
if(v_c==102&&v_z==v_a+2&&seed_octet(v_s,v_a+1)==110){
v_kind=1;
}
else if(v_c==115&&v_z==v_a+6&&seed_octet(v_s,v_a+1)==116&&seed_octet(v_s,v_a+2)==114&&seed_octet(v_s,v_a+3)==117&&seed_octet(v_s,v_a+4)==99&&seed_octet(v_s,v_a+5)==116){
v_kind=2;
}
else if(v_c==101&&v_z==v_a+4&&seed_octet(v_s,v_a+1)==110&&seed_octet(v_s,v_a+2)==117&&seed_octet(v_s,v_a+3)==109){
v_kind=3;
}
}
if(v_kind!=0){
__auto_type v_end=v_z;
__auto_type v_j=v_i+2;
while(v_j<seed_count(v_spans)){
__auto_type v_lo=seed_at(v_spans,v_j);
__auto_type v_hi=seed_at(v_spans,v_j+1);
if(seed_octet(v_s,v_lo)==123){
break;
}
if(seed_octet(v_s,v_lo)==58&&v_hi==v_lo+1){
__auto_type v_p=v_hi;
while(v_p<seed_length(v_s)&&(seed_octet(v_s,v_p)==32||seed_octet(v_s,v_p)==9)){
v_p+=1;
}
if(v_p==seed_length(v_s)||seed_octet(v_s,v_p)==10||seed_octet(v_s,v_p)==13||seed_octet(v_s,v_p)==47){
break;
}
}
v_end=v_hi;
v_j+=2;
}
seed_at(v_rows,v_n)=v_kind;
seed_at(v_rows,v_n+1)=v_a;
seed_at(v_rows,v_n+2)=v_end;
v_n+=3;
}
v_i+=2;
}
return v_n;
}
int32_t bfcore_binding(Array v_tokens,int32_t v_allow_try,Array v_plan){
seed_at(v_plan,0)=0;
seed_at(v_plan,1)=0;
seed_at(v_plan,2)=0;
seed_at(v_plan,3)=0;
if(seed_at(v_tokens,0)!=1&&seed_at(v_tokens,0)!=2){
return -1;
}
__auto_type v_i=1;
__auto_type v_joined=false;
if(seed_at(v_tokens,v_i)==8){
v_i+=1;
seed_at(v_plan,1)=v_i;
if(seed_at(v_tokens,v_i)==11){
v_i+=1;
if(seed_at(v_tokens,v_i)==3){
v_i+=1;
}
}
seed_at(v_plan,0)=v_i;
if(seed_at(v_tokens,v_i)!=1&&seed_at(v_tokens,v_i)!=2){
return -1;
}
__auto_type v_vector=seed_at(v_tokens,v_i)==2;
v_i+=1;
if(v_vector&&seed_at(v_tokens,v_i)==14){
v_i+=1;
seed_at(v_plan,0)=v_i;
if(seed_at(v_tokens,v_i)!=1&&seed_at(v_tokens,v_i)!=2){
return -1;
}
v_i+=1;
seed_at(v_plan,0)=v_i;
v_joined=seed_at(v_tokens,v_i)==19;
if(!v_joined&&seed_at(v_tokens,v_i)!=15){
return -15;
}
v_i+=1;
}
if(!v_joined&&seed_at(v_tokens,v_i)==12){
v_i+=1;
seed_at(v_plan,0)=v_i;
if(seed_at(v_tokens,v_i)!=13){
return -13;
}
v_i+=1;
}
seed_at(v_plan,2)=v_i;
}
if(!v_joined){
seed_at(v_plan,0)=v_i;
if(seed_at(v_tokens,v_i)!=17){
return -17;
}
v_i+=1;
}
if(seed_at(v_tokens,v_i)==18){
seed_at(v_plan,0)=v_i;
if(v_allow_try==0||seed_at(v_plan,1)!=0){
return -18;
}
seed_at(v_plan,3)=1;
v_i+=1;
}
return v_i;
}
int32_t bfcore_body_step(int32_t v_a,int32_t v_b,int32_t v_c,Array v_state){
__auto_type v_phase=seed_at(v_state,0);
seed_at(v_state,2)=0;
if(v_phase==0){
if(v_a!=6){
return -6;
}
seed_at(v_state,0)=1;
seed_at(v_state,2)=1;
return 1;
}
if(v_phase==3){
seed_at(v_state,0)=2;
if(v_a==38){
seed_at(v_state,2)=1;
return 18;
}
return 19;
}
if(v_phase==4){
seed_at(v_state,0)=1;
seed_at(v_state,2)=1;
if(v_a==39){
return 20;
}
if(v_a==40){
return 21;
}
return -39;
}
if(v_phase==11){
if((seed_at(v_state,1)==0&&v_a==33)||(seed_at(v_state,1)!=2&&v_a==46)){
if(v_b!=1&&v_b!=2&&v_b!=34&&v_b!=35){
return -1;
}
seed_at(v_state,2)=2;
if(v_a==33){
seed_at(v_state,1)=2;
return 42;
}
seed_at(v_state,1)=1;
return 43;
}
return 44;
}
if(v_phase==8){
seed_at(v_state,2)=1;
if(v_a==4){
return 31;
}
if(v_a==12){
return 32;
}
if(v_a==11&&v_b==3){
seed_at(v_state,2)=2;
return 34;
}
if(v_a==44||v_a==11){
return 33;
}
if(v_a==32){
if(v_b!=33){
return -33;
}
if(v_c!=1&&v_c!=2&&v_c!=34&&v_c!=35){
return -45;
}
seed_at(v_state,2)=3;
return 35;
}
if(v_a==1||v_a==2||v_a==34||v_a==35||v_a==45){
return 36;
}
seed_at(v_state,2)=0;
return -44;
}
if(v_phase==9){
if(v_a==4){
seed_at(v_state,2)=1;
return 37;
}
if(v_a==12){
seed_at(v_state,2)=1;
return 38;
}
return 39;
}
if(v_phase==10){
if(v_a==39){
seed_at(v_state,2)=1;
return 40;
}
return 41;
}
if(v_phase==6||v_phase==7){
__auto_type v_close=5;
if(v_phase==7){
v_close=13;
}
if(v_a==v_close){
seed_at(v_state,2)=1;
return 27;
}
if(v_a==9){
if(v_b==v_close){
seed_at(v_state,2)=2;
return 27;
}
seed_at(v_state,2)=1;
return 28;
}
if(v_phase==7&&v_a==10&&seed_at(v_state,1)==1){
seed_at(v_state,2)=1;
return 29;
}
return 30;
}
if(v_phase==5){
seed_at(v_state,0)=1;
if(v_a==41){
seed_at(v_state,2)=1;
return 22;
}
if(v_a==42){
seed_at(v_state,2)=1;
if(v_b==20){
seed_at(v_state,2)=2;
return 22;
}
return 23;
}
if(v_a==43){
return 24;
}
return 25;
}
if(v_a==7){
seed_at(v_state,2)=1;
return 0;
}
if(v_a==10){
seed_at(v_state,0)=1;
seed_at(v_state,2)=1;
return 1;
}
if(v_phase==2){
return -10;
}
if(v_a==0){
return -7;
}
seed_at(v_state,2)=1;
if(v_a==20){
seed_at(v_state,1)+=1;
return 2;
}
if(v_a==21){
return 3;
}
if(v_a==28){
return 8;
}
if(v_a==29){
return 9;
}
if(v_a==30){
if(v_b!=1&&v_b!=2&&v_b!=34&&v_b!=35){
return -1;
}
if(v_c!=31){
return -31;
}
seed_at(v_state,0)=4;
seed_at(v_state,2)=3;
return 10;
}
seed_at(v_state,0)=2;
if(v_a==22||v_a==3||v_a==23){
seed_at(v_state,2)=0;
return 4;
}
if(v_a==24){
if(v_b==7||v_b==10){
return 5;
}
return 6;
}
if(v_a==25||v_a==26){
return 7;
}
if(v_a==32&&(v_c==34||v_c==35)){
if(v_b!=33){
return -33;
}
seed_at(v_state,2)=3;
if(v_c==34){
return 11;
}
return 12;
}
if(v_a==36){
if(v_b!=4){
return -4;
}
seed_at(v_state,2)=2;
return 13;
}
if((v_a==1||v_a==2||v_a==34||v_a==35)&&v_b==38){
seed_at(v_state,2)=2;
return 14;
}
seed_at(v_state,0)=3;
seed_at(v_state,2)=0;
return 15;
}
int32_t bfcore_match_head(Array v_t,int32_t v_after,Array v_plan){
__auto_type v_i=0;
if(v_after!=0){
if(seed_at(v_t,v_i)==9){
v_i+=1;
}
if(seed_at(v_t,v_i)==10){
v_i+=1;
}
}
seed_at(v_plan,0)=v_i;
if(seed_at(v_t,v_i)==7){
seed_at(v_plan,0)+=1;
return 0;
}
if(seed_at(v_t,v_i)!=1&&seed_at(v_t,v_i)!=2){
return -1;
}
seed_at(v_plan,1)=v_i;
v_i+=1;
if(seed_at(v_t,v_i)!=4){
seed_at(v_plan,0)=v_i;
return 1;
}
v_i+=1;
seed_at(v_plan,0)=v_i;
if(seed_at(v_t,v_i)!=1&&seed_at(v_t,v_i)!=2){
return -1;
}
seed_at(v_plan,2)=v_i;
v_i+=1;
seed_at(v_plan,0)=v_i;
if(seed_at(v_t,v_i)!=5){
return -5;
}
seed_at(v_plan,0)+=1;
return 2;
}
int32_t bfcore_cycles(Array v_offset,Array v_edge,Array v_work,Array v_mark){
__auto_type v_n=seed_count(v_mark);
__auto_type v_serial=0;
__auto_type v_top=0;
__auto_type v_depth=0;
__auto_type v_root=-1;
while(v_root+1<v_n){
v_root+=1;
if(seed_at(v_work,v_root*6)!=0){
continue;
}
seed_at(v_work,4)=v_root;
v_depth=1;
while(v_depth>0){
__auto_type v_v=seed_at(v_work,(v_depth-1)*6+4);
__auto_type v_p=v_v*6;
if(seed_at(v_work,v_p)==0){
v_serial+=1;
seed_at(v_work,v_p)=v_serial;
seed_at(v_work,v_p+1)=v_serial;
seed_at(v_work,v_p+2)=seed_at(v_offset,v_v);
seed_at(v_work,v_p+3)=1;
seed_at(v_work,v_top*6+5)=v_v;
v_top+=1;
}
__auto_type v_cursor=seed_at(v_work,v_p+2);
if(v_cursor<seed_at(v_offset,v_v+1)){
__auto_type v_w=seed_at(v_edge,v_cursor);
__auto_type v_q=v_w*6;
seed_at(v_work,v_p+2)+=1;
if(v_w==v_v){
seed_at(v_mark,v_v)=1;
}
if(seed_at(v_work,v_q)==0){
seed_at(v_work,v_depth*6+4)=v_w;
v_depth+=1;
}
else if(seed_at(v_work,v_q+3)!=0&&seed_at(v_work,v_q)<seed_at(v_work,v_p+1)){
seed_at(v_work,v_p+1)=seed_at(v_work,v_q);
}
continue;
}
v_depth-=1;
if(v_depth>0){
__auto_type v_parent=seed_at(v_work,(v_depth-1)*6+4)*6;
if(seed_at(v_work,v_p+1)<seed_at(v_work,v_parent+1)){
seed_at(v_work,v_parent+1)=seed_at(v_work,v_p+1);
}
}
if(seed_at(v_work,v_p+1)==seed_at(v_work,v_p)){
__auto_type v_multi=seed_at(v_work,(v_top-1)*6+5)!=v_v;
while(v_top>0){
v_top-=1;
__auto_type v_member=seed_at(v_work,v_top*6+5);
seed_at(v_work,v_member*6+3)=0;
if(v_multi){
seed_at(v_mark,v_member)=1;
}
if(v_member==v_v){
break;
}
}
}
}
}
return v_serial;
}
int32_t bfcore_ast_links(Array v_post,Array v_tree,Array v_stack){
__auto_type v_size=0;
__auto_type v_out=0;
__auto_type v_i=-1;
while(v_i+1<seed_count(v_post)){
v_i+=1;
__auto_type v_x=seed_at(v_post,v_i);
if(v_x>=0){
seed_at(v_stack,v_size)=v_x;
v_size+=1;
}
else {
if(v_size<2){
return -1;
}
seed_at(v_tree,v_out)=-v_x-1;
seed_at(v_tree,v_out+1)=seed_at(v_stack,v_size-2);
seed_at(v_tree,v_out+2)=seed_at(v_stack,v_size-1);
v_size-=1;
v_out+=3;
}
}
if(v_size!=1){
return -1;
}
return v_out;
}
int32_t bfcore_push_slot(Array v_slots,int32_t v_position,int32_t v_edit){
if(v_position==0){
return 0;
}
if(v_position<1||v_position>seed_count(v_slots)){
return -1;
}
if(seed_at(v_slots,v_position-1)>=0){
return -2;
}
seed_at(v_slots,v_position-1)=v_edit;
return 1;
}
int32_t bfcore_scope_step(Array v_heads,Array v_rows,int32_t v_op,int32_t v_symbol,int32_t v_base){
if(v_op==0){
return seed_at(v_heads,v_symbol);
}
if(v_op==1){
__auto_type v_index=seed_count(v_rows)/2-1;
__auto_type v_prev=seed_at(v_heads,v_symbol);
if(v_prev>=v_base){
return -1;
}
seed_at(v_rows,v_index*2)=v_symbol;
seed_at(v_rows,v_index*2+1)=v_prev;
seed_at(v_heads,v_symbol)=v_index;
return v_index;
}
__auto_type v_end=seed_count(v_rows)/2;
while(v_end>v_base){
v_end-=1;
seed_at(v_heads,seed_at(v_rows,v_end*2))=seed_at(v_rows,v_end*2+1);
}
return v_end;
}
int32_t bfcore_ast_build(Array v_powers,Array v_tree){
__auto_type v_n=seed_count(v_powers);
__auto_type v_limit=seed_count(v_tree);
if(v_limit/3<v_n){
return -1;
}
__auto_type v_top=v_limit;
__auto_type v_pos=0;
__auto_type v_i=-1;
while(v_i+1<=v_n){
v_i+=1;
while(v_top<v_limit){
__auto_type v_op=seed_at(v_tree,v_top);
if(v_i<v_n&&seed_at(v_powers,v_op)<seed_at(v_powers,v_i)){
break;
}
v_top+=1;
__auto_type v_left=0;
if(v_top<v_limit){
v_left=seed_at(v_tree,v_top)+1;
}
seed_at(v_tree,v_pos)=v_op;
seed_at(v_tree,v_pos+1)=v_left;
seed_at(v_tree,v_pos+2)=v_op+1;
v_pos+=3;
}
if(v_i<v_n){
v_top-=1;
seed_at(v_tree,v_top)=v_i;
}
}
return v_pos;
}
int32_t bfcore_module_visit(Array v_active,Array v_bindings,int32_t v_path,int32_t v_name,int32_t v_mode){
if(v_mode==1){
seed_at(v_active,v_path)=0;
return 0;
}
if(seed_at(v_active,v_path)!=0){
return -1;
}
if(seed_at(v_bindings,v_name)>=0){
if(seed_at(v_bindings,v_name)!=v_path){
return -2;
}
return 0;
}
if(v_mode==2){
return -3;
}
seed_at(v_active,v_path)=1;
seed_at(v_bindings,v_name)=v_path;
return 1;
}
