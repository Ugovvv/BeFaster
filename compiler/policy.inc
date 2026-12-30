static int32_t bfcore_growth(int32_t v_capacity,int32_t v_need){
if(v_capacity>1073741823){
return v_need;
}
__auto_type v_doubled=v_capacity*2;
if(v_doubled<4&&v_need<=4){
return 4;
}
if(v_doubled<v_need){
return v_need;
}
return v_doubled;
}
static int64_t bfcore_threshold(int64_t v_live,int64_t v_minimum){
if(v_live<v_minimum/2){
return v_minimum;
}
if(v_live>4611686018427387903){
return 9223372036854775807;
}
return v_live*2;
}
static int32_t bfcore_trim(int32_t v_capacity,int32_t v_used){
if(v_capacity>=256&&v_used==0){
return 1;
}
return 0;
}
