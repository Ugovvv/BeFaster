// Generated from compiler/bfup.bfster by scripts/bootstrap.py
int32_t bfcore_plan(const char * v148, int32_t v158, Array v169);
int32_t bfcore_status(int32_t v1133, int32_t v1146);
int32_t bfcore_plan(const char * v148, int32_t v158, Array v169) {
int32_t v204 = ((int32_t)1LL);
int32_t v227 = ((int32_t)2LL);
int32_t v250 = ((int32_t)3LL);
int32_t v272 = ((int32_t)4LL);
int32_t v291 = ((int32_t)5LL);
int32_t t1 = v169.len;
int32_t t2 = t1;
for (int32_t v310 = ((int32_t)0LL); v310 < t2; ++v310) {
int32_t t3 = v310;
((int32_t *)v169.data)[t3] = ((int32_t)0LL);
}
bool t4 = strcmp(v148, "\150\145\154\160") == 0;
bool t5 = t4;
if (!t5) {
bool t6 = strcmp(v148, "\055\150") == 0;
t5 = t6; }
bool t7 = t5;
if (!t7) {
bool t8 = strcmp(v148, "\055\055\150\145\154\160") == 0;
t7 = t8; }
if (t7) {
return ((int32_t)0LL);
} else {
}
bool t9 = strcmp(v148, "\154\151\163\164") == 0;
bool t10 = t9;
if (t10) {
int32_t t11 = v158;
bool t12 = t11 == ((int32_t)1LL);
t10 = t12; }
if (t10) {
return ((int32_t)1LL);
} else {
}
bool t13 = strcmp(v148, "\151\156\163\164\141\154\154") == 0;
bool t14 = t13;
if (t14) {
int32_t t15 = v158;
bool t16 = t15 == ((int32_t)1LL);
bool t17 = t16;
if (!t17) {
int32_t t18 = v158;
bool t19 = t18 == ((int32_t)2LL);
t17 = t19; }
t14 = t17; }
if (t14) {
int32_t t20 = checked_index(((int32_t)0LL), v169.len, 16);
((int32_t *)v169.data)[t20] = ((int32_t)1LL);
int32_t t21 = checked_index(((int32_t)1LL), v169.len, 17);
((int32_t *)v169.data)[t21] = ((int32_t)2LL);
int32_t t22 = v158;
bool t23 = t22 == ((int32_t)1LL);
if (t23) {
return ((int32_t)2LL);
} else {
}
return ((int32_t)3LL);
} else {
}
bool t24 = strcmp(v148, "\146\145\164\143\150") == 0;
bool t25 = t24;
if (t25) {
int32_t t26 = v158;
bool t27 = t26 == ((int32_t)2LL);
t25 = t27; }
if (t25) {
int32_t t28 = checked_index(((int32_t)0LL), v169.len, 22);
((int32_t *)v169.data)[t28] = ((int32_t)1LL);
int32_t t29 = checked_index(((int32_t)1LL), v169.len, 23);
((int32_t *)v169.data)[t29] = ((int32_t)5LL);
return ((int32_t)3LL);
} else {
}
bool t30 = strcmp(v148, "\162\157\154\154\142\141\143\153") == 0;
bool t31 = t30;
if (t31) {
int32_t t32 = v158;
bool t33 = t32 == ((int32_t)1LL);
t31 = t33; }
if (t31) {
int32_t t34 = checked_index(((int32_t)0LL), v169.len, 26);
((int32_t *)v169.data)[t34] = ((int32_t)2LL);
return ((int32_t)5LL);
} else {
}
bool t35 = strcmp(v148, "\165\163\145") == 0;
bool t36 = t35;
if (t36) {
int32_t t37 = v158;
bool t38 = t37 == ((int32_t)2LL);
t36 = t38; }
if (t36) {
int32_t t39 = checked_index(((int32_t)0LL), v169.len, 29);
((int32_t *)v169.data)[t39] = ((int32_t)2LL);
return ((int32_t)3LL);
} else {
}
bool t40 = strcmp(v148, "\162\165\156") == 0;
if (t40) {
int32_t t41 = checked_index(((int32_t)0LL), v169.len, 32);
((int32_t *)v169.data)[t41] = ((int32_t)3LL);
return ((int32_t)4LL);
} else {
}
bool t42 = strcmp(v148, "\160\141\164\150") == 0;
bool t43 = t42;
if (t43) {
int32_t t44 = v158;
bool t45 = t44 == ((int32_t)1LL);
t43 = t45; }
if (t43) {
int32_t t46 = checked_index(((int32_t)0LL), v169.len, 35);
((int32_t *)v169.data)[t46] = ((int32_t)4LL);
return ((int32_t)4LL);
} else {
}
bool t47 = strcmp(v148, "\166\145\162\151\146\171") == 0;
bool t48 = t47;
if (t48) {
int32_t t49 = v158;
bool t50 = t49 == ((int32_t)1LL);
t48 = t50; }
if (t48) {
int32_t t51 = checked_index(((int32_t)0LL), v169.len, 38);
((int32_t *)v169.data)[t51] = ((int32_t)5LL);
return ((int32_t)4LL);
} else {
}
return ((int32_t)-1LL);
}
int32_t bfcore_status(int32_t v1133, int32_t v1146) {
int32_t t52 = v1133;
bool t53 = t52 == ((int32_t)1LL);
bool t54 = t53;
if (t54) {
int32_t t55 = v1146;
bool t56 = t55 == ((int32_t)0LL);
t54 = t56; }
if (t54) {
return ((int32_t)3LL);
} else {
}
int32_t t57 = v1133;
int32_t t58 = v1146;
int32_t t59 = add_i32(t57, t58, 45);
return t59;
}
