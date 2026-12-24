// Generated from compiler/core.bfster by scripts/bootstrap.py
static bool bfcore_letter(int32_t v151);
static bool bfcore_decimal(int32_t v243);
static bool bfcore_digit(int32_t v295, int32_t v303);
static int32_t bfcore_digits(Array v447, int32_t v457, int32_t v469);
static bool bfcore_pair(int32_t v772, int32_t v780);
static int32_t bfcore_hex4(Array v1073, int32_t v1083, int32_t v1093);
static int32_t bfcore_validate_literal(Array v1484, int32_t v1494, int32_t v1504);
int32_t bfcore_scan(Array v2512, Array v2522);
int32_t bfcore_token_info(Array v5743, Array v5753, Array v5768);
static bool bfcore_propagate(Array v7521, int32_t v7541, int32_t v7551);
int32_t bfcore_linear(Array v7849, Array v7862);
int32_t bfcore_ownership(Array v8323, Array v8336, Array v8349, int32_t v8369, int32_t v8378);
int32_t bfcore_loan(Array v9427, Array v9440, Array v9453, int32_t v9473, int32_t v9485, int32_t v9497);
int32_t bfcore_binary_rule(const char * v10631, int32_t v10640);
int32_t bfcore_postfix(Array v11193, Array v11209);
int32_t bfcore_layout(Array v11900, Array v11916, Array v11936);
int32_t bfcore_assemble(Array v14017, Array v14032, int32_t v14048, Array v14059);
int32_t bfcore_api(Array v14917, Array v14927, Array v14942);
static bool bfcore_letter(int32_t v151) {
int32_t t1 = v151;
bool t2 = t1 == ((int32_t)95LL);
bool t3 = t2;
if (!t3) {
int32_t t4 = v151;
bool t5 = t4 >= ((int32_t)65LL);
bool t6 = t5;
if (t6) {
int32_t t7 = v151;
bool t8 = t7 <= ((int32_t)90LL);
t6 = t8; }
t3 = t6; }
bool t9 = t3;
if (!t9) {
int32_t t10 = v151;
bool t11 = t10 >= ((int32_t)97LL);
bool t12 = t11;
if (t12) {
int32_t t13 = v151;
bool t14 = t13 <= ((int32_t)122LL);
t12 = t14; }
t9 = t12; }
return t9;
}
static bool bfcore_decimal(int32_t v243) {
int32_t t15 = v243;
bool t16 = t15 >= ((int32_t)48LL);
bool t17 = t16;
if (t17) {
int32_t t18 = v243;
bool t19 = t18 <= ((int32_t)57LL);
t17 = t19; }
return t17;
}
static bool bfcore_digit(int32_t v295, int32_t v303) {
int32_t t20 = v295;
bool t21 = bfcore_decimal(t20);
if (t21) {
int32_t t22 = v295;
int32_t t23 = sub_i32(t22, ((int32_t)48LL), 11);
int32_t t24 = v303;
bool t25 = t23 < t24;
return t25;
} else {
}
int32_t t26 = v303;
bool t27 = t26 == ((int32_t)16LL);
bool t28 = t27;
if (t28) {
int32_t t29 = v295;
bool t30 = t29 >= ((int32_t)65LL);
bool t31 = t30;
if (t31) {
int32_t t32 = v295;
bool t33 = t32 <= ((int32_t)70LL);
t31 = t33; }
bool t34 = t31;
if (!t34) {
int32_t t35 = v295;
bool t36 = t35 >= ((int32_t)97LL);
bool t37 = t36;
if (t37) {
int32_t t38 = v295;
bool t39 = t38 <= ((int32_t)102LL);
t37 = t39; }
t34 = t37; }
t28 = t34; }
return t28;
}
static int32_t bfcore_digits(Array v447, int32_t v457, int32_t v469) {
bool v494 = false;
int32_t t40 = v457;
int32_t v513 = t40;
for (;;) {
int32_t t41 = v513;
int32_t t42 = bf_text_length(v447, 17);
bool t43 = t41 < t42;
if (!(t43)) break;
int32_t t44 = v513;
int32_t t45 = bf_text_octet(v447, t44, 18);
int32_t t46 = v469;
bool t47 = bfcore_digit(t45, t46);
if (t47) {
v494 = true;
} else {
int32_t t48 = v513;
int32_t t49 = bf_text_octet(v447, t48, 20);
bool t50 = t49 == ((int32_t)95LL);
bool t51 = t50;
if (t51) {
bool t52 = v494;
t51 = t52; }
if (t51) {
v494 = false;
} else {
break;
}
}
int32_t t53 = v513;
int32_t t54 = add_i32(t53, ((int32_t)1LL), 24);
v513 = t54;
}
bool t55 = v494;
bool t56 = !(t55);
if (t56) {
int32_t t57 = v513;
int32_t t58 = sub_i32(0, t57, 26);
int32_t t59 = sub_i32(t58, ((int32_t)1LL), 26);
return t59;
} else {
}
int32_t t60 = v513;
return t60;
}
static bool bfcore_pair(int32_t v772, int32_t v780) {
int32_t t61 = v772;
int32_t t62 = v780;
bool t63 = t61 == t62;
if (t63) {
int32_t t64 = v772;
bool t65 = t64 == ((int32_t)58LL);
bool t66 = t65;
if (!t66) {
int32_t t67 = v772;
bool t68 = t67 == ((int32_t)60LL);
t66 = t68; }
bool t69 = t66;
if (!t69) {
int32_t t70 = v772;
bool t71 = t70 == ((int32_t)46LL);
t69 = t71; }
bool t72 = t69;
if (!t72) {
int32_t t73 = v772;
bool t74 = t73 == ((int32_t)61LL);
t72 = t74; }
bool t75 = t72;
if (!t75) {
int32_t t76 = v772;
bool t77 = t76 == ((int32_t)38LL);
t75 = t77; }
bool t78 = t75;
if (!t78) {
int32_t t79 = v772;
bool t80 = t79 == ((int32_t)124LL);
t78 = t80; }
return t78;
} else {
}
int32_t t81 = v780;
bool t82 = t81 == ((int32_t)61LL);
bool t83 = t82;
if (t83) {
int32_t t84 = v772;
bool t85 = t84 == ((int32_t)33LL);
bool t86 = t85;
if (!t86) {
int32_t t87 = v772;
bool t88 = t87 == ((int32_t)60LL);
t86 = t88; }
bool t89 = t86;
if (!t89) {
int32_t t90 = v772;
bool t91 = t90 == ((int32_t)62LL);
t89 = t91; }
bool t92 = t89;
if (!t92) {
int32_t t93 = v772;
bool t94 = t93 == ((int32_t)43LL);
t92 = t94; }
bool t95 = t92;
if (!t95) {
int32_t t96 = v772;
bool t97 = t96 == ((int32_t)45LL);
t95 = t97; }
bool t98 = t95;
if (!t98) {
int32_t t99 = v772;
bool t100 = t99 == ((int32_t)42LL);
t98 = t100; }
bool t101 = t98;
if (!t101) {
int32_t t102 = v772;
bool t103 = t102 == ((int32_t)47LL);
t101 = t103; }
bool t104 = t101;
if (!t104) {
int32_t t105 = v772;
bool t106 = t105 == ((int32_t)37LL);
t104 = t106; }
t83 = t104; }
return t83;
}
static int32_t bfcore_hex4(Array v1073, int32_t v1083, int32_t v1093) {
int32_t t107 = v1093;
int32_t t108 = v1083;
int32_t t109 = sub_i32(t107, t108, 36);
bool t110 = t109 < ((int32_t)4LL);
if (t110) {
return ((int32_t)-1LL);
} else {
}
int32_t v1154 = ((int32_t)0LL);
int32_t t111 = ((int32_t)4LL);
for (int32_t v1168 = ((int32_t)0LL); v1168 < t111; ++v1168) {
int32_t t112 = v1083;
int32_t t113 = v1168;
int32_t t114 = add_i32(t112, t113, 40);
int32_t v1191 = t114;
int32_t t115 = v1191;
int32_t t116 = bf_text_octet(v1073, t115, 41);
int32_t v1215 = t116;
int32_t t117 = v1215;
bool t118 = bfcore_decimal(t117);
if (t118) {
int32_t t119 = v1154;
int32_t t120 = mul_i32(t119, ((int32_t)16LL), 43);
int32_t t121 = v1215;
int32_t t122 = add_i32(t120, t121, 43);
int32_t t123 = sub_i32(t122, ((int32_t)48LL), 43);
v1154 = t123;
} else {
int32_t t124 = v1215;
bool t125 = t124 >= ((int32_t)65LL);
bool t126 = t125;
if (t126) {
int32_t t127 = v1215;
bool t128 = t127 <= ((int32_t)70LL);
t126 = t128; }
if (t126) {
int32_t t129 = v1154;
int32_t t130 = mul_i32(t129, ((int32_t)16LL), 45);
int32_t t131 = v1215;
int32_t t132 = add_i32(t130, t131, 45);
int32_t t133 = sub_i32(t132, ((int32_t)55LL), 45);
v1154 = t133;
} else {
int32_t t134 = v1215;
bool t135 = t134 >= ((int32_t)97LL);
bool t136 = t135;
if (t136) {
int32_t t137 = v1215;
bool t138 = t137 <= ((int32_t)102LL);
t136 = t138; }
if (t136) {
int32_t t139 = v1154;
int32_t t140 = mul_i32(t139, ((int32_t)16LL), 47);
int32_t t141 = v1215;
int32_t t142 = add_i32(t140, t141, 47);
int32_t t143 = sub_i32(t142, ((int32_t)87LL), 47);
v1154 = t143;
} else {
return ((int32_t)-1LL);
}
}
}
}
int32_t t144 = v1154;
return t144;
}
static int32_t bfcore_validate_literal(Array v1484, int32_t v1494, int32_t v1504) {
int32_t t145 = v1494;
int32_t v1528 = t145;
int32_t v1544 = ((int32_t)0LL);
for (;;) {
int32_t t146 = v1528;
int32_t t147 = v1504;
bool t148 = t146 < t147;
if (!(t148)) break;
int32_t t149 = v1528;
int32_t t150 = bf_text_octet(v1484, t149, 56);
int32_t v1586 = t150;
int32_t t151 = v1528;
int32_t t152 = add_i32(t151, ((int32_t)1LL), 57);
v1528 = t152;
int32_t t153 = v1586;
bool t154 = t153 == ((int32_t)0LL);
if (t154) {
v1544 = ((int32_t)-7LL);
continue;
} else {
}
int32_t t155 = v1586;
bool t156 = t155 < ((int32_t)32LL);
if (t156) {
return ((int32_t)-6LL);
} else {
}
int32_t t157 = v1586;
bool t158 = t157 != ((int32_t)92LL);
if (t158) {
continue;
} else {
}
int32_t t159 = v1528;
int32_t t160 = v1504;
bool t161 = t159 == t160;
if (t161) {
return ((int32_t)-6LL);
} else {
}
int32_t t162 = v1528;
int32_t t163 = bf_text_octet(v1484, t162, 67);
int32_t v1807 = t163;
int32_t t164 = v1528;
int32_t t165 = add_i32(t164, ((int32_t)1LL), 68);
v1528 = t165;
int32_t t166 = v1807;
bool t167 = t166 == ((int32_t)117LL);
if (t167) {
int32_t t168 = v1528;
int32_t t169 = v1504;
int32_t t170 = bfcore_hex4(v1484, t168, t169);
int32_t v1878 = t170;
int32_t t171 = v1528;
int32_t t172 = add_i32(t171, ((int32_t)4LL), 71);
v1528 = t172;
int32_t t173 = v1878;
bool t174 = t173 < ((int32_t)0LL);
bool t175 = t174;
if (!t175) {
int32_t t176 = v1878;
bool t177 = t176 >= ((int32_t)56320LL);
bool t178 = t177;
if (t178) {
int32_t t179 = v1878;
bool t180 = t179 <= ((int32_t)57343LL);
t178 = t180; }
t175 = t178; }
if (t175) {
return ((int32_t)-6LL);
} else {
}
int32_t t181 = v1878;
bool t182 = t181 == ((int32_t)0LL);
if (t182) {
v1544 = ((int32_t)-7LL);
} else {
}
int32_t t183 = v1878;
bool t184 = t183 >= ((int32_t)55296LL);
bool t185 = t184;
if (t185) {
int32_t t186 = v1878;
bool t187 = t186 <= ((int32_t)56319LL);
t185 = t187; }
if (t185) {
int32_t t188 = v1504;
int32_t t189 = v1528;
int32_t t190 = sub_i32(t188, t189, 77);
bool t191 = t190 < ((int32_t)6LL);
bool t192 = t191;
if (!t192) {
int32_t t193 = v1528;
int32_t t194 = bf_text_octet(v1484, t193, 77);
bool t195 = t194 != ((int32_t)92LL);
t192 = t195; }
bool t196 = t192;
if (!t196) {
int32_t t197 = v1528;
int32_t t198 = add_i32(t197, ((int32_t)1LL), 77);
int32_t t199 = bf_text_octet(v1484, t198, 77);
bool t200 = t199 != ((int32_t)117LL);
t196 = t200; }
if (t196) {
return ((int32_t)-6LL);
} else {
}
int32_t t201 = v1528;
int32_t t202 = add_i32(t201, ((int32_t)2LL), 79);
int32_t t203 = v1504;
int32_t t204 = bfcore_hex4(v1484, t202, t203);
int32_t v2237 = t204;
int32_t t205 = v2237;
bool t206 = t205 < ((int32_t)56320LL);
bool t207 = t206;
if (!t207) {
int32_t t208 = v2237;
bool t209 = t208 > ((int32_t)57343LL);
t207 = t209; }
if (t207) {
return ((int32_t)-6LL);
} else {
}
int32_t t210 = v1528;
int32_t t211 = add_i32(t210, ((int32_t)6LL), 82);
v1528 = t211;
} else {
}
} else {
int32_t t212 = v1807;
bool t213 = t212 == ((int32_t)34LL);
bool t214 = t213;
if (!t214) {
int32_t t215 = v1807;
bool t216 = t215 == ((int32_t)47LL);
t214 = t216; }
bool t217 = t214;
if (!t217) {
int32_t t218 = v1807;
bool t219 = t218 == ((int32_t)92LL);
t217 = t219; }
bool t220 = t217;
if (!t220) {
int32_t t221 = v1807;
bool t222 = t221 == ((int32_t)98LL);
t220 = t222; }
bool t223 = t220;
if (!t223) {
int32_t t224 = v1807;
bool t225 = t224 == ((int32_t)102LL);
t223 = t225; }
bool t226 = t223;
if (!t226) {
int32_t t227 = v1807;
bool t228 = t227 == ((int32_t)110LL);
t226 = t228; }
bool t229 = t226;
if (!t229) {
int32_t t230 = v1807;
bool t231 = t230 == ((int32_t)114LL);
t229 = t231; }
bool t232 = t229;
if (!t232) {
int32_t t233 = v1807;
bool t234 = t233 == ((int32_t)116LL);
t232 = t234; }
bool t235 = !(t232);
if (t235) {
return ((int32_t)-6LL);
} else {
}
}
}
int32_t t236 = v1544;
return t236;
}
int32_t bfcore_scan(Array v2512, Array v2522) {
int32_t t237 = bf_text_length(v2512, 88);
int32_t v2553 = t237;
int32_t v2578 = ((int32_t)0LL);
int32_t v2592 = ((int32_t)0LL);
for (;;) {
int32_t t238 = v2578;
int32_t t239 = v2553;
bool t240 = t238 < t239;
if (!(t240)) break;
int32_t t241 = v2578;
int32_t v2627 = t241;
int32_t t242 = v2578;
int32_t t243 = bf_text_octet(v2512, t242, 93);
int32_t v2649 = t243;
int32_t t244 = v2578;
int32_t t245 = add_i32(t244, ((int32_t)1LL), 94);
v2578 = t245;
int32_t v2695 = ((int32_t)-1LL);
int32_t t246 = v2578;
int32_t t247 = v2553;
bool t248 = t246 < t247;
if (t248) {
int32_t t249 = v2578;
int32_t t250 = bf_text_octet(v2512, t249, 97);
v2695 = t250;
} else {
}
int32_t t251 = v2649;
bool t252 = t251 == ((int32_t)32LL);
bool t253 = t252;
if (!t253) {
int32_t t254 = v2649;
bool t255 = t254 == ((int32_t)9LL);
t253 = t255; }
bool t256 = t253;
if (!t256) {
int32_t t257 = v2649;
bool t258 = t257 == ((int32_t)10LL);
t256 = t258; }
bool t259 = t256;
if (!t259) {
int32_t t260 = v2649;
bool t261 = t260 == ((int32_t)12LL);
t259 = t261; }
bool t262 = t259;
if (!t262) {
int32_t t263 = v2649;
bool t264 = t263 == ((int32_t)13LL);
t262 = t264; }
if (t262) {
continue;
} else {
}
int32_t t265 = v2649;
bool t266 = t265 == ((int32_t)47LL);
bool t267 = t266;
if (t267) {
int32_t t268 = v2695;
bool t269 = t268 == ((int32_t)47LL);
t267 = t269; }
if (t267) {
for (;;) {
int32_t t270 = v2578;
int32_t t271 = v2553;
bool t272 = t270 < t271;
bool t273 = t272;
if (t273) {
int32_t t274 = v2578;
int32_t t275 = bf_text_octet(v2512, t274, 101);
bool t276 = t275 != ((int32_t)10LL);
t273 = t276; }
if (!(t273)) break;
int32_t t277 = v2578;
int32_t t278 = add_i32(t277, ((int32_t)1LL), 102);
v2578 = t278;
}
continue;
} else {
}
int32_t t279 = v2649;
bool t280 = t279 == ((int32_t)47LL);
bool t281 = t280;
if (t281) {
int32_t t282 = v2695;
bool t283 = t282 == ((int32_t)42LL);
t281 = t283; }
if (t281) {
int32_t t284 = v2578;
int32_t t285 = add_i32(t284, ((int32_t)1LL), 105);
v2578 = t285;
for (;;) {
int32_t t286 = v2578;
int32_t t287 = add_i32(t286, ((int32_t)1LL), 106);
int32_t t288 = v2553;
bool t289 = t287 < t288;
bool t290 = t289;
if (t290) {
int32_t t291 = v2578;
int32_t t292 = bf_text_octet(v2512, t291, 106);
bool t293 = t292 == ((int32_t)42LL);
bool t294 = t293;
if (t294) {
int32_t t295 = v2578;
int32_t t296 = add_i32(t295, ((int32_t)1LL), 106);
int32_t t297 = bf_text_octet(v2512, t296, 106);
bool t298 = t297 == ((int32_t)47LL);
t294 = t298; }
bool t299 = !(t294);
t290 = t299; }
if (!(t290)) break;
int32_t t300 = v2578;
int32_t t301 = add_i32(t300, ((int32_t)1LL), 107);
v2578 = t301;
}
int32_t t302 = v2578;
int32_t t303 = add_i32(t302, ((int32_t)1LL), 108);
int32_t t304 = v2553;
bool t305 = t303 >= t304;
if (t305) {
int32_t t306 = checked_index(((int32_t)0LL), v2522.len, 109);
int32_t t307 = v2627;
((int32_t *)v2522.data)[t306] = t307;
return ((int32_t)-1LL);
} else {
}
int32_t t308 = v2578;
int32_t t309 = add_i32(t308, ((int32_t)2LL), 111);
v2578 = t309;
continue;
} else {
}
int32_t t310 = v2649;
bool t311 = bfcore_letter(t310);
if (t311) {
for (;;) {
int32_t t312 = v2578;
int32_t t313 = v2553;
bool t314 = t312 < t313;
bool t315 = t314;
if (t315) {
int32_t t316 = v2578;
int32_t t317 = bf_text_octet(v2512, t316, 114);
bool t318 = bfcore_letter(t317);
bool t319 = t318;
if (!t319) {
int32_t t320 = v2578;
int32_t t321 = bf_text_octet(v2512, t320, 114);
bool t322 = bfcore_decimal(t321);
t319 = t322; }
t315 = t319; }
if (!(t315)) break;
int32_t t323 = v2578;
int32_t t324 = add_i32(t323, ((int32_t)1LL), 115);
v2578 = t324;
}
} else {
int32_t t325 = v2649;
bool t326 = bfcore_decimal(t325);
if (t326) {
int32_t v3403 = ((int32_t)10LL);
int32_t t327 = v2649;
bool t328 = t327 == ((int32_t)48LL);
if (t328) {
int32_t t329 = v2695;
bool t330 = t329 == ((int32_t)120LL);
if (t330) {
v3403 = ((int32_t)16LL);
} else {
int32_t t331 = v2695;
bool t332 = t331 == ((int32_t)98LL);
if (t332) {
v3403 = ((int32_t)2LL);
} else {
int32_t t333 = v2695;
bool t334 = t333 == ((int32_t)111LL);
if (t334) {
v3403 = ((int32_t)8LL);
} else {
}
}
}
} else {
}
int32_t t335 = v3403;
bool t336 = t335 != ((int32_t)10LL);
if (t336) {
int32_t t337 = v2578;
int32_t t338 = add_i32(t337, ((int32_t)1LL), 126);
int32_t t339 = v3403;
int32_t t340 = bfcore_digits(v2512, t338, t339);
v2578 = t340;
int32_t t341 = v2578;
bool t342 = t341 >= ((int32_t)0LL);
bool t343 = t342;
if (t343) {
int32_t t344 = v2578;
int32_t t345 = v2553;
bool t346 = t344 < t345;
t343 = t346; }
bool t347 = t343;
if (t347) {
int32_t t348 = v2578;
int32_t t349 = bf_text_octet(v2512, t348, 127);
bool t350 = bfcore_decimal(t349);
bool t351 = t350;
if (!t351) {
int32_t t352 = v2578;
int32_t t353 = bf_text_octet(v2512, t352, 127);
bool t354 = bfcore_letter(t353);
bool t355 = t354;
if (t355) {
int32_t t356 = v2578;
int32_t t357 = bf_text_octet(v2512, t356, 127);
bool t358 = t357 != ((int32_t)95LL);
t355 = t358; }
t351 = t355; }
t347 = t351; }
if (t347) {
int32_t t359 = checked_index(((int32_t)0LL), v2522.len, 128);
int32_t t360 = v2578;
((int32_t *)v2522.data)[t359] = t360;
return ((int32_t)-2LL);
} else {
}
} else {
int32_t t361 = v2627;
int32_t t362 = bfcore_digits(v2512, t361, ((int32_t)10LL));
v2578 = t362;
int32_t t363 = v2578;
bool t364 = t363 >= ((int32_t)0LL);
bool t365 = t364;
if (t365) {
int32_t t366 = v2578;
int32_t t367 = add_i32(t366, ((int32_t)1LL), 132);
int32_t t368 = v2553;
bool t369 = t367 < t368;
t365 = t369; }
bool t370 = t365;
if (t370) {
int32_t t371 = v2578;
int32_t t372 = bf_text_octet(v2512, t371, 132);
bool t373 = t372 == ((int32_t)46LL);
t370 = t373; }
bool t374 = t370;
if (t374) {
int32_t t375 = v2578;
int32_t t376 = add_i32(t375, ((int32_t)1LL), 132);
int32_t t377 = bf_text_octet(v2512, t376, 132);
bool t378 = bfcore_decimal(t377);
t374 = t378; }
if (t374) {
int32_t t379 = v2578;
int32_t t380 = add_i32(t379, ((int32_t)1LL), 133);
int32_t t381 = bfcore_digits(v2512, t380, ((int32_t)10LL));
v2578 = t381;
} else {
}
int32_t t382 = v2578;
bool t383 = t382 >= ((int32_t)0LL);
bool t384 = t383;
if (t384) {
int32_t t385 = v2578;
int32_t t386 = v2553;
bool t387 = t385 < t386;
t384 = t387; }
bool t388 = t384;
if (t388) {
int32_t t389 = v2578;
int32_t t390 = bf_text_octet(v2512, t389, 134);
bool t391 = t390 == ((int32_t)69LL);
bool t392 = t391;
if (!t392) {
int32_t t393 = v2578;
int32_t t394 = bf_text_octet(v2512, t393, 134);
bool t395 = t394 == ((int32_t)101LL);
t392 = t395; }
t388 = t392; }
if (t388) {
int32_t t396 = v2578;
int32_t t397 = add_i32(t396, ((int32_t)1LL), 135);
v2578 = t397;
int32_t t398 = v2578;
int32_t t399 = v2553;
bool t400 = t398 < t399;
bool t401 = t400;
if (t401) {
int32_t t402 = v2578;
int32_t t403 = bf_text_octet(v2512, t402, 136);
bool t404 = t403 == ((int32_t)43LL);
bool t405 = t404;
if (!t405) {
int32_t t406 = v2578;
int32_t t407 = bf_text_octet(v2512, t406, 136);
bool t408 = t407 == ((int32_t)45LL);
t405 = t408; }
t401 = t405; }
if (t401) {
int32_t t409 = v2578;
int32_t t410 = add_i32(t409, ((int32_t)1LL), 137);
v2578 = t410;
} else {
}
int32_t t411 = v2578;
int32_t t412 = bfcore_digits(v2512, t411, ((int32_t)10LL));
v2578 = t412;
} else {
}
}
int32_t t413 = v2578;
bool t414 = t413 < ((int32_t)0LL);
if (t414) {
int32_t t415 = checked_index(((int32_t)0LL), v2522.len, 140);
int32_t t416 = v2578;
int32_t t417 = sub_i32(0, t416, 140);
int32_t t418 = sub_i32(t417, ((int32_t)1LL), 140);
((int32_t *)v2522.data)[t415] = t418;
return ((int32_t)-3LL);
} else {
}
} else {
int32_t t419 = v2649;
bool t420 = t419 == ((int32_t)34LL);
if (t420) {
bool v4449 = false;
bool v4481 = false;
for (;;) {
if (!(true)) break;
int32_t t421 = v2578;
int32_t t422 = v2553;
bool t423 = t421 >= t422;
bool t424 = t423;
if (!t424) {
int32_t t425 = v2578;
int32_t t426 = bf_text_octet(v2512, t425, 146);
bool t427 = t426 == ((int32_t)10LL);
t424 = t427; }
bool t428 = t424;
if (!t428) {
int32_t t429 = v2578;
int32_t t430 = bf_text_octet(v2512, t429, 146);
bool t431 = t430 == ((int32_t)13LL);
t428 = t431; }
if (t428) {
int32_t t432 = checked_index(((int32_t)0LL), v2522.len, 147);
int32_t t433 = v2627;
((int32_t *)v2522.data)[t432] = t433;
return ((int32_t)-4LL);
} else {
}
int32_t t434 = v2578;
int32_t t435 = bf_text_octet(v2512, t434, 149);
int32_t v4672 = t435;
int32_t t436 = v2578;
int32_t t437 = add_i32(t436, ((int32_t)1LL), 150);
v2578 = t437;
bool t438 = v4449;
bool t439 = !(t438);
bool t440 = t439;
if (t440) {
int32_t t441 = v4672;
bool t442 = t441 == ((int32_t)34LL);
t440 = t442; }
if (t440) {
break;
} else {
}
int32_t t443 = v4672;
bool t444 = t443 == ((int32_t)92LL);
bool t445 = t444;
if (!t445) {
int32_t t446 = v4672;
bool t447 = t446 < ((int32_t)32LL);
t445 = t447; }
if (t445) {
v4481 = true;
} else {
}
bool t448 = v4449;
bool t449 = !(t448);
bool t450 = t449;
if (t450) {
int32_t t451 = v4672;
bool t452 = t451 == ((int32_t)92LL);
t450 = t452; }
v4449 = t450;
}
bool t453 = v4481;
if (t453) {
int32_t t454 = v2627;
int32_t t455 = add_i32(t454, ((int32_t)1LL), 157);
int32_t t456 = v2578;
int32_t t457 = sub_i32(t456, ((int32_t)1LL), 157);
int32_t t458 = bfcore_validate_literal(v2512, t455, t457);
int32_t v4946 = t458;
int32_t t459 = v4946;
bool t460 = t459 < ((int32_t)0LL);
if (t460) {
int32_t t461 = checked_index(((int32_t)0LL), v2522.len, 159);
int32_t t462 = v2627;
((int32_t *)v2522.data)[t461] = t462;
int32_t t463 = checked_index(((int32_t)1LL), v2522.len, 160);
int32_t t464 = v2578;
((int32_t *)v2522.data)[t463] = t464;
int32_t t465 = v4946;
return t465;
} else {
}
} else {
}
} else {
int32_t t466 = v2649;
int32_t t467 = v2695;
bool t468 = bfcore_pair(t466, t467);
if (t468) {
int32_t t469 = v2578;
int32_t t470 = add_i32(t469, ((int32_t)1LL), 163);
v2578 = t470;
int32_t t471 = v2649;
bool t472 = t471 == ((int32_t)46LL);
bool t473 = t472;
if (t473) {
int32_t t474 = v2578;
int32_t t475 = v2553;
bool t476 = t474 < t475;
t473 = t476; }
bool t477 = t473;
if (t477) {
int32_t t478 = v2578;
int32_t t479 = bf_text_octet(v2512, t478, 164);
bool t480 = t479 == ((int32_t)61LL);
t477 = t480; }
if (t477) {
int32_t t481 = v2578;
int32_t t482 = add_i32(t481, ((int32_t)1LL), 165);
v2578 = t482;
} else {
}
} else {
int32_t t483 = v2649;
bool t484 = t483 == ((int32_t)64LL);
bool t485 = t484;
if (!t485) {
int32_t t486 = v2649;
bool t487 = t486 == ((int32_t)38LL);
t485 = t487; }
bool t488 = t485;
if (!t488) {
int32_t t489 = v2649;
bool t490 = t489 == ((int32_t)40LL);
t488 = t490; }
bool t491 = t488;
if (!t491) {
int32_t t492 = v2649;
bool t493 = t492 == ((int32_t)41LL);
t491 = t493; }
bool t494 = t491;
if (!t494) {
int32_t t495 = v2649;
bool t496 = t495 == ((int32_t)91LL);
t494 = t496; }
bool t497 = t494;
if (!t497) {
int32_t t498 = v2649;
bool t499 = t498 == ((int32_t)93LL);
t497 = t499; }
bool t500 = t497;
if (!t500) {
int32_t t501 = v2649;
bool t502 = t501 == ((int32_t)123LL);
t500 = t502; }
bool t503 = t500;
if (!t503) {
int32_t t504 = v2649;
bool t505 = t504 == ((int32_t)125LL);
t503 = t505; }
bool t506 = t503;
if (!t506) {
int32_t t507 = v2649;
bool t508 = t507 == ((int32_t)43LL);
t506 = t508; }
bool t509 = t506;
if (!t509) {
int32_t t510 = v2649;
bool t511 = t510 == ((int32_t)45LL);
t509 = t511; }
bool t512 = t509;
if (!t512) {
int32_t t513 = v2649;
bool t514 = t513 == ((int32_t)42LL);
t512 = t514; }
bool t515 = t512;
if (!t515) {
int32_t t516 = v2649;
bool t517 = t516 == ((int32_t)47LL);
t515 = t517; }
bool t518 = t515;
if (!t518) {
int32_t t519 = v2649;
bool t520 = t519 == ((int32_t)37LL);
t518 = t520; }
bool t521 = t518;
if (!t521) {
int32_t t522 = v2649;
bool t523 = t522 == ((int32_t)60LL);
t521 = t523; }
bool t524 = t521;
if (!t524) {
int32_t t525 = v2649;
bool t526 = t525 == ((int32_t)62LL);
t524 = t526; }
bool t527 = t524;
if (!t527) {
int32_t t528 = v2649;
bool t529 = t528 == ((int32_t)61LL);
t527 = t529; }
bool t530 = t527;
if (!t530) {
int32_t t531 = v2649;
bool t532 = t531 == ((int32_t)33LL);
t530 = t532; }
bool t533 = t530;
if (!t533) {
int32_t t534 = v2649;
bool t535 = t534 == ((int32_t)44LL);
t533 = t535; }
bool t536 = t533;
if (!t536) {
int32_t t537 = v2649;
bool t538 = t537 == ((int32_t)58LL);
t536 = t538; }
bool t539 = t536;
if (!t539) {
int32_t t540 = v2649;
bool t541 = t540 == ((int32_t)59LL);
t539 = t541; }
bool t542 = t539;
if (!t542) {
int32_t t543 = v2649;
bool t544 = t543 == ((int32_t)46LL);
t542 = t544; }
bool t545 = !(t542);
if (t545) {
int32_t t546 = checked_index(((int32_t)0LL), v2522.len, 167);
int32_t t547 = v2627;
((int32_t *)v2522.data)[t546] = t547;
return ((int32_t)-5LL);
} else {
}
}
}
}
}
int32_t t548 = v2592;
int32_t t549 = checked_index(t548, v2522.len, 169);
int32_t t550 = v2627;
((int32_t *)v2522.data)[t549] = t550;
int32_t t551 = v2592;
int32_t t552 = add_i32(t551, ((int32_t)1LL), 170);
int32_t t553 = checked_index(t552, v2522.len, 170);
int32_t t554 = v2578;
((int32_t *)v2522.data)[t553] = t554;
int32_t t555 = v2592;
int32_t t556 = add_i32(t555, ((int32_t)2LL), 171);
v2592 = t556;
}
int32_t t557 = v2592;
return t557;
}
int32_t bfcore_token_info(Array v5743, Array v5753, Array v5768) {
int32_t v5800 = ((int32_t)0LL);
int32_t v5816 = ((int32_t)0LL);
int32_t t558 = v5768.len;
int32_t t559 = div_i32(t558, ((int32_t)2LL), 179);
int32_t t560 = t559;
for (int32_t v5835 = ((int32_t)0LL); v5835 < t560; ++v5835) {
int32_t t561 = v5835;
int32_t t562 = mul_i32(t561, ((int32_t)2LL), 180);
int32_t v5875 = t562;
int32_t v5897 = ((int32_t)0LL);
int32_t t563 = bf_text_length(v5743, 182);
int32_t v5918 = t563;
int32_t t564 = v5875;
int32_t t565 = v5753.len;
bool t566 = t564 < t565;
if (t566) {
int32_t t567 = v5875;
int32_t t568 = checked_index(t567, v5753.len, 184);
int32_t t569 = ((int32_t *)v5753.data)[t568];
v5918 = t569;
v5897 = ((int32_t)7LL);
int32_t t570 = v5875;
int32_t t571 = add_i32(t570, ((int32_t)1LL), 186);
int32_t t572 = checked_index(t571, v5753.len, 186);
int32_t t573 = ((int32_t *)v5753.data)[t572];
int32_t t574 = v5918;
int32_t t575 = add_i32(t574, ((int32_t)1LL), 186);
bool t576 = t573 == t575;
if (t576) {
int32_t t577 = v5918;
int32_t t578 = bf_text_octet(v5743, t577, 187);
int32_t v6077 = t578;
int32_t t579 = v6077;
bool t580 = t579 == ((int32_t)58LL);
if (t580) {
v5897 = ((int32_t)1LL);
int32_t t581 = v5816;
int32_t t582 = add_i32(t581, ((int32_t)1LL), 190);
v5816 = t582;
} else {
int32_t t583 = v6077;
bool t584 = t583 == ((int32_t)123LL);
if (t584) {
v5897 = ((int32_t)2LL);
} else {
int32_t t585 = v6077;
bool t586 = t585 == ((int32_t)125LL);
if (t586) {
v5897 = ((int32_t)3LL);
} else {
int32_t t587 = v6077;
bool t588 = t587 == ((int32_t)59LL);
if (t588) {
v5897 = ((int32_t)4LL);
} else {
int32_t t589 = v6077;
bool t590 = t589 == ((int32_t)40LL);
bool t591 = t590;
if (!t591) {
int32_t t592 = v6077;
bool t593 = t592 == ((int32_t)91LL);
t591 = t593; }
if (t591) {
v5897 = ((int32_t)5LL);
} else {
int32_t t594 = v6077;
bool t595 = t594 == ((int32_t)41LL);
bool t596 = t595;
if (!t596) {
int32_t t597 = v6077;
bool t598 = t597 == ((int32_t)93LL);
t596 = t598; }
if (t596) {
v5897 = ((int32_t)6LL);
} else {
}
}
}
}
}
}
} else {
}
} else {
}
int32_t v6518 = ((int32_t)-1LL);
int32_t t599 = v5800;
bool t600 = t599 == ((int32_t)0LL);
if (t600) {
v6518 = ((int32_t)0LL);
} else {
}
int32_t t601 = v5918;
int32_t v6584 = t601;
for (;;) {
int32_t t602 = v6584;
int32_t t603 = v5800;
bool t604 = t602 > t603;
if (!(t604)) break;
int32_t t605 = v6584;
int32_t t606 = sub_i32(t605, ((int32_t)1LL), 206);
v6584 = t606;
int32_t t607 = v6584;
int32_t t608 = bf_text_octet(v5743, t607, 207);
bool t609 = t608 == ((int32_t)10LL);
if (t609) {
int32_t t610 = v6584;
int32_t t611 = add_i32(t610, ((int32_t)1LL), 208);
v6518 = t611;
break;
} else {
}
}
int32_t v6733 = ((int32_t)-1LL);
int32_t t612 = v6518;
bool t613 = t612 >= ((int32_t)0LL);
if (t613) {
v6733 = ((int32_t)0LL);
for (;;) {
int32_t t614 = v6518;
int32_t t615 = v5918;
bool t616 = t614 < t615;
if (!(t616)) break;
int32_t t617 = v6518;
int32_t t618 = bf_text_octet(v5743, t617, 214);
int32_t v6840 = t618;
int32_t t619 = v6840;
bool t620 = t619 == ((int32_t)32LL);
if (t620) {
int32_t t621 = v6733;
int32_t t622 = add_i32(t621, ((int32_t)1LL), 216);
v6733 = t622;
} else {
int32_t t623 = v6840;
bool t624 = t623 == ((int32_t)9LL);
if (t624) {
int32_t t625 = v6733;
bool t626 = t625 > ((int32_t)2147483643LL);
if (t626) {
return ((int32_t)-1LL);
} else {
}
int32_t t627 = v6733;
int32_t t628 = add_i32(t627, ((int32_t)4LL), 220);
v6733 = t628;
} else {
break;
}
}
int32_t t629 = v6518;
int32_t t630 = add_i32(t629, ((int32_t)1LL), 223);
v6518 = t630;
}
} else {
}
int32_t t631 = v5897;
bool t632 = t631 == ((int32_t)0LL);
if (t632) {
v6733 = ((int32_t)0LL);
} else {
int32_t t633 = v5875;
int32_t t634 = add_i32(t633, ((int32_t)1LL), 227);
int32_t t635 = checked_index(t634, v5753.len, 227);
int32_t t636 = ((int32_t *)v5753.data)[t635];
v5800 = t636;
}
int32_t t637 = v5875;
int32_t t638 = checked_index(t637, v5768.len, 228);
int32_t t639 = v5897;
((int32_t *)v5768.data)[t638] = t639;
int32_t t640 = v5875;
int32_t t641 = add_i32(t640, ((int32_t)1LL), 229);
int32_t t642 = checked_index(t641, v5768.len, 229);
int32_t t643 = v6733;
((int32_t *)v5768.data)[t642] = t643;
}
int32_t t644 = v5816;
return t644;
}
static bool bfcore_propagate(Array v7521, int32_t v7541, int32_t v7551) {
int32_t t645 = v7541;
bool t646 = t645 >= ((int32_t)0LL);
bool t647 = t646;
if (t647) {
int32_t t648 = v7541;
int32_t t649 = checked_index(t648, v7521.len, 236);
int32_t t650 = ((int32_t *)v7521.data)[t649];
bool t651 = t650 == ((int32_t)0LL);
bool t652 = t651;
if (!t652) {
int32_t t653 = v7541;
int32_t t654 = checked_index(t653, v7521.len, 236);
int32_t t655 = ((int32_t *)v7521.data)[t654];
int32_t t656 = v7551;
bool t657 = t655 > t656;
t652 = t657; }
t647 = t652; }
if (t647) {
int32_t t658 = v7541;
int32_t t659 = checked_index(t658, v7521.len, 237);
int32_t t660 = v7551;
((int32_t *)v7521.data)[t659] = t660;
return true;
} else {
}
return false;
}
int32_t bfcore_linear(Array v7849, Array v7862) {
int32_t v7895 = ((int32_t)0LL);
for (;;) {
int32_t t661 = v7895;
int32_t t662 = v7849.len;
bool t663 = t661 < t662;
if (!(t663)) break;
int32_t t664 = v7895;
int32_t t665 = checked_index(t664, v7849.len, 246);
int32_t t666 = ((int32_t *)v7849.data)[t665];
int32_t v7942 = t666;
int32_t t667 = v7895;
int32_t t668 = add_i32(t667, ((int32_t)1LL), 247);
int32_t t669 = checked_index(t668, v7849.len, 247);
int32_t t670 = ((int32_t *)v7849.data)[t669];
int32_t v7966 = t670;
int32_t t671 = v7966;
bool t672 = t671 >= ((int32_t)0LL);
if (t672) {
int32_t t673 = v7942;
bool t674 = t673 == ((int32_t)2LL);
bool t675 = t674;
if (!t675) {
int32_t t676 = v7942;
bool t677 = t676 == ((int32_t)3LL);
t675 = t677; }
bool t678 = t675;
if (t678) {
int32_t t679 = v7966;
int32_t t680 = checked_index(t679, v7862.len, 249);
int32_t t681 = ((int32_t *)v7862.data)[t680];
bool t682 = t681 == ((int32_t)1LL);
t678 = t682; }
if (t678) {
int32_t t683 = v7895;
return t683;
} else {
}
int32_t t684 = v7942;
bool t685 = t684 == ((int32_t)2LL);
bool t686 = t685;
if (!t686) {
int32_t t687 = v7942;
bool t688 = t687 == ((int32_t)4LL);
t686 = t688; }
if (t686) {
int32_t t689 = v7966;
int32_t t690 = checked_index(t689, v7862.len, 252);
((int32_t *)v7862.data)[t690] = ((int32_t)1LL);
} else {
int32_t t691 = v7942;
bool t692 = t691 == ((int32_t)1LL);
if (t692) {
int32_t t693 = v7966;
int32_t t694 = checked_index(t693, v7862.len, 254);
((int32_t *)v7862.data)[t694] = ((int32_t)0LL);
} else {
}
}
} else {
}
int32_t t695 = v7942;
bool t696 = t695 == ((int32_t)2LL);
bool t697 = t696;
if (t697) {
int32_t t698 = v7895;
int32_t t699 = add_i32(t698, ((int32_t)2LL), 255);
int32_t t700 = checked_index(t699, v7849.len, 255);
int32_t t701 = ((int32_t *)v7849.data)[t700];
bool t702 = t701 >= ((int32_t)0LL);
t697 = t702; }
if (t697) {
int32_t t703 = v7895;
int32_t t704 = add_i32(t703, ((int32_t)2LL), 256);
int32_t t705 = checked_index(t704, v7849.len, 256);
int32_t t706 = ((int32_t *)v7849.data)[t705];
int32_t t707 = checked_index(t706, v7862.len, 256);
((int32_t *)v7862.data)[t707] = ((int32_t)0LL);
} else {
}
int32_t t708 = v7895;
int32_t t709 = add_i32(t708, ((int32_t)4LL), 257);
v7895 = t709;
}
return ((int32_t)-1LL);
}
int32_t bfcore_ownership(Array v8323, Array v8336, Array v8349, int32_t v8369, int32_t v8378) {
int32_t t710 = v8349.len;
int32_t v8406 = t710;
int32_t t711 = v8406;
int32_t t712 = t711;
for (int32_t v8435 = ((int32_t)0LL); v8435 < t712; ++v8435) {
int32_t t713 = v8435;
int32_t t714 = checked_index(t713, v8349.len, 263);
((int32_t *)v8349.data)[t714] = ((int32_t)0LL);
}
int32_t t715 = checked_index(((int32_t)0LL), v8349.len, 264);
int32_t t716 = v8378;
((int32_t *)v8349.data)[t715] = t716;
bool v8500 = true;
for (;;) {
bool t717 = v8500;
if (!(t717)) break;
v8500 = false;
int32_t t718 = v8406;
int32_t t719 = t718;
for (int32_t v8570 = ((int32_t)0LL); v8570 < t719; ++v8570) {
int32_t t720 = v8570;
int32_t t721 = checked_index(t720, v8349.len, 269);
int32_t t722 = ((int32_t *)v8349.data)[t721];
int32_t v8597 = t722;
int32_t t723 = v8597;
bool t724 = t723 == ((int32_t)0LL);
if (t724) {
continue;
} else {
}
int32_t t725 = v8570;
int32_t t726 = mul_i32(t725, ((int32_t)4LL), 272);
int32_t v8679 = t726;
int32_t t727 = v8679;
int32_t t728 = checked_index(t727, v8323.len, 273);
int32_t t729 = ((int32_t *)v8323.data)[t728];
int32_t v8705 = t729;
for (;;) {
int32_t t730 = v8705;
int32_t t731 = v8679;
int32_t t732 = add_i32(t731, ((int32_t)1LL), 274);
int32_t t733 = checked_index(t732, v8323.len, 274);
int32_t t734 = ((int32_t *)v8323.data)[t733];
bool t735 = t730 < t734;
if (!(t735)) break;
int32_t t736 = v8705;
int32_t t737 = checked_index(t736, v8336.len, 275);
int32_t t738 = ((int32_t *)v8336.data)[t737];
int32_t v8770 = t738;
int32_t t739 = v8705;
int32_t t740 = add_i32(t739, ((int32_t)1LL), 276);
int32_t t741 = checked_index(t740, v8336.len, 276);
int32_t t742 = ((int32_t *)v8336.data)[t741];
int32_t t743 = v8369;
bool t744 = t742 == t743;
if (t744) {
int32_t t745 = v8770;
bool t746 = t745 == ((int32_t)2LL);
bool t747 = t746;
if (!t747) {
int32_t t748 = v8770;
bool t749 = t748 == ((int32_t)3LL);
t747 = t749; }
bool t750 = t747;
if (t750) {
int32_t t751 = v8597;
bool t752 = t751 == ((int32_t)1LL);
t750 = t752; }
if (t750) {
int32_t t753 = v8705;
int32_t t754 = add_i32(t753, ((int32_t)3LL), 278);
int32_t t755 = checked_index(t754, v8336.len, 278);
int32_t t756 = ((int32_t *)v8336.data)[t755];
return t756;
} else {
}
int32_t t757 = v8770;
bool t758 = t757 == ((int32_t)1LL);
if (t758) {
v8597 = ((int32_t)2LL);
} else {
int32_t t759 = v8770;
bool t760 = t759 == ((int32_t)2LL);
bool t761 = t760;
if (!t761) {
int32_t t762 = v8770;
bool t763 = t762 == ((int32_t)4LL);
t761 = t763; }
if (t761) {
v8597 = ((int32_t)1LL);
} else {
}
}
} else {
}
int32_t t764 = v8770;
bool t765 = t764 == ((int32_t)2LL);
bool t766 = t765;
if (t766) {
int32_t t767 = v8705;
int32_t t768 = add_i32(t767, ((int32_t)2LL), 283);
int32_t t769 = checked_index(t768, v8336.len, 283);
int32_t t770 = ((int32_t *)v8336.data)[t769];
int32_t t771 = v8369;
bool t772 = t770 == t771;
t766 = t772; }
if (t766) {
v8597 = ((int32_t)2LL);
} else {
}
int32_t t773 = v8705;
int32_t t774 = add_i32(t773, ((int32_t)4LL), 285);
v8705 = t774;
}
int32_t t775 = v8679;
int32_t t776 = add_i32(t775, ((int32_t)2LL), 286);
int32_t t777 = checked_index(t776, v8323.len, 286);
int32_t t778 = ((int32_t *)v8323.data)[t777];
int32_t t779 = v8597;
bool t780 = bfcore_propagate(v8349, t778, t779);
if (t780) {
v8500 = true;
} else {
}
int32_t t781 = v8679;
int32_t t782 = add_i32(t781, ((int32_t)3LL), 288);
int32_t t783 = checked_index(t782, v8323.len, 288);
int32_t t784 = ((int32_t *)v8323.data)[t783];
int32_t t785 = v8597;
bool t786 = bfcore_propagate(v8349, t784, t785);
if (t786) {
v8500 = true;
} else {
}
}
}
return ((int32_t)-1LL);
}
int32_t bfcore_loan(Array v9427, Array v9440, Array v9453, int32_t v9473, int32_t v9485, int32_t v9497) {
int32_t t787 = v9453.len;
int32_t v9527 = t787;
bool v9556 = true;
for (;;) {
bool t788 = v9556;
if (!(t788)) break;
v9556 = false;
int32_t t789 = v9527;
int32_t t790 = t789;
for (int32_t v9626 = ((int32_t)0LL); v9626 < t790; ++v9626) {
int32_t t791 = v9527;
int32_t t792 = v9626;
int32_t t793 = sub_i32(t791, t792, 299);
int32_t t794 = sub_i32(t793, ((int32_t)1LL), 299);
int32_t v9658 = t794;
int32_t t795 = v9658;
int32_t t796 = checked_index(t795, v9453.len, 300);
int32_t t797 = ((int32_t *)v9453.data)[t796];
bool t798 = t797 == ((int32_t)0LL);
if (t798) {
continue;
} else {
}
int32_t t799 = v9658;
int32_t t800 = mul_i32(t799, ((int32_t)4LL), 302);
int32_t v9745 = t800;
int32_t t801 = v9745;
int32_t t802 = add_i32(t801, ((int32_t)2LL), 303);
int32_t t803 = checked_index(t802, v9427.len, 303);
int32_t t804 = ((int32_t *)v9427.data)[t803];
int32_t v9771 = t804;
int32_t t805 = v9745;
int32_t t806 = add_i32(t805, ((int32_t)3LL), 304);
int32_t t807 = checked_index(t806, v9427.len, 304);
int32_t t808 = ((int32_t *)v9427.data)[t807];
int32_t v9802 = t808;
int32_t t809 = v9771;
bool t810 = t809 >= ((int32_t)0LL);
bool t811 = t810;
if (t811) {
int32_t t812 = v9771;
int32_t t813 = checked_index(t812, v9453.len, 305);
int32_t t814 = ((int32_t *)v9453.data)[t813];
bool t815 = t814 == ((int32_t)2LL);
t811 = t815; }
bool t816 = t811;
if (!t816) {
int32_t t817 = v9802;
bool t818 = t817 >= ((int32_t)0LL);
bool t819 = t818;
if (t819) {
int32_t t820 = v9802;
int32_t t821 = checked_index(t820, v9453.len, 305);
int32_t t822 = ((int32_t *)v9453.data)[t821];
bool t823 = t822 == ((int32_t)2LL);
t819 = t823; }
t816 = t819; }
bool v9833 = t816;
int32_t t824 = v9745;
int32_t t825 = add_i32(t824, ((int32_t)1LL), 306);
int32_t t826 = checked_index(t825, v9427.len, 306);
int32_t t827 = ((int32_t *)v9427.data)[t826];
int32_t v9915 = t827;
for (;;) {
int32_t t828 = v9915;
int32_t t829 = v9745;
int32_t t830 = checked_index(t829, v9427.len, 307);
int32_t t831 = ((int32_t *)v9427.data)[t830];
bool t832 = t828 > t831;
if (!(t832)) break;
int32_t t833 = v9915;
int32_t t834 = sub_i32(t833, ((int32_t)4LL), 308);
v9915 = t834;
int32_t t835 = v9915;
int32_t t836 = checked_index(t835, v9440.len, 309);
int32_t t837 = ((int32_t *)v9440.data)[t836];
int32_t v10003 = t837;
int32_t t838 = v9915;
int32_t t839 = add_i32(t838, ((int32_t)1LL), 310);
int32_t t840 = checked_index(t839, v9440.len, 310);
int32_t t841 = ((int32_t *)v9440.data)[t840];
int32_t v10035 = t841;
int32_t t842 = v10003;
bool t843 = t842 == ((int32_t)5LL);
bool t844 = t843;
if (t844) {
int32_t t845 = v10035;
int32_t t846 = v9473;
bool t847 = t845 == t846;
t844 = t847; }
if (t844) {
v9833 = false;
} else {
int32_t t848 = v10003;
bool t849 = t848 == ((int32_t)6LL);
if (t849) {
int32_t t850 = v10035;
int32_t t851 = v9473;
bool t852 = t850 == t851;
if (t852) {
v9833 = true;
} else {
bool t853 = v9833;
bool t854 = t853;
if (t854) {
int32_t t855 = v10035;
int32_t t856 = v9485;
bool t857 = t855 == t856;
t854 = t857; }
bool t858 = t854;
if (t858) {
int32_t t859 = v9497;
bool t860 = t859 == ((int32_t)1LL);
bool t861 = t860;
if (!t861) {
int32_t t862 = v9915;
int32_t t863 = add_i32(t862, ((int32_t)2LL), 316);
int32_t t864 = checked_index(t863, v9440.len, 316);
int32_t t865 = ((int32_t *)v9440.data)[t864];
bool t866 = t865 == ((int32_t)1LL);
t861 = t866; }
t858 = t861; }
if (t858) {
int32_t t867 = v9915;
int32_t t868 = add_i32(t867, ((int32_t)3LL), 317);
int32_t t869 = checked_index(t868, v9440.len, 317);
int32_t t870 = ((int32_t *)v9440.data)[t869];
return t870;
} else {
}
}
} else {
}
}
}
bool t871 = v9833;
bool t872 = t871;
if (t872) {
int32_t t873 = v9658;
int32_t t874 = checked_index(t873, v9453.len, 318);
int32_t t875 = ((int32_t *)v9453.data)[t874];
bool t876 = t875 != ((int32_t)2LL);
t872 = t876; }
if (t872) {
int32_t t877 = v9658;
int32_t t878 = checked_index(t877, v9453.len, 319);
((int32_t *)v9453.data)[t878] = ((int32_t)2LL);
v9556 = true;
} else {
}
}
}
return ((int32_t)-1LL);
}
int32_t bfcore_binary_rule(const char * v10631, int32_t v10640) {
bool t879 = strcmp(v10631, "\075\075") == 0;
bool t880 = t879;
if (!t880) {
bool t881 = strcmp(v10631, "\041\075") == 0;
t880 = t881; }
if (t880) {
int32_t t882 = v10640;
bool t883 = t882 != ((int32_t)5LL);
if (t883) {
return ((int32_t)1LL);
} else {
}
} else {
bool t884 = strcmp(v10631, "\046\046") == 0;
bool t885 = t884;
if (!t885) {
bool t886 = strcmp(v10631, "\174\174") == 0;
t885 = t886; }
if (t885) {
int32_t t887 = v10640;
bool t888 = t887 == ((int32_t)3LL);
if (t888) {
return ((int32_t)1LL);
} else {
}
} else {
int32_t t889 = v10640;
bool t890 = t889 == ((int32_t)1LL);
bool t891 = t890;
if (!t891) {
int32_t t892 = v10640;
bool t893 = t892 == ((int32_t)2LL);
t891 = t893; }
if (t891) {
bool t894 = strcmp(v10631, "\074") == 0;
bool t895 = t894;
if (!t895) {
bool t896 = strcmp(v10631, "\076") == 0;
t895 = t896; }
bool t897 = t895;
if (!t897) {
bool t898 = strcmp(v10631, "\074\075") == 0;
t897 = t898; }
bool t899 = t897;
if (!t899) {
bool t900 = strcmp(v10631, "\076\075") == 0;
t899 = t900; }
if (t899) {
return ((int32_t)1LL);
} else {
}
bool t901 = strcmp(v10631, "\053") == 0;
bool t902 = t901;
if (!t902) {
bool t903 = strcmp(v10631, "\055") == 0;
t902 = t903; }
bool t904 = t902;
if (!t904) {
bool t905 = strcmp(v10631, "\052") == 0;
t904 = t905; }
bool t906 = t904;
if (!t906) {
bool t907 = strcmp(v10631, "\057") == 0;
t906 = t907; }
bool t908 = t906;
if (!t908) {
bool t909 = strcmp(v10631, "\045") == 0;
bool t910 = t909;
if (t910) {
int32_t t911 = v10640;
bool t912 = t911 == ((int32_t)1LL);
t910 = t912; }
t908 = t910; }
if (t908) {
return ((int32_t)2LL);
} else {
}
} else {
}
}
}
return ((int32_t)0LL);
}
int32_t bfcore_postfix(Array v11193, Array v11209) {
int32_t t913 = v11193.len;
int32_t v11243 = t913;
int32_t t914 = v11209.len;
int32_t v11272 = t914;
int32_t t915 = v11272;
int32_t v11305 = t915;
int32_t v11325 = ((int32_t)0LL);
int32_t t916 = v11243;
int32_t t917 = t916;
bool more11339 = ((int32_t)0LL) <= t917; for (int32_t v11339=((int32_t)0LL); more11339; more11339=(v11339!=t917), v11339+=more11339) {
int32_t t918 = v11325;
int32_t t919 = checked_index(t918, v11209.len, 347);
int32_t t920 = v11339;
((int32_t *)v11209.data)[t919] = t920;
int32_t t921 = v11325;
int32_t t922 = add_i32(t921, ((int32_t)1LL), 348);
v11325 = t922;
for (;;) {
int32_t t923 = v11305;
int32_t t924 = v11272;
bool t925 = t923 < t924;
if (!(t925)) break;
int32_t t926 = v11305;
int32_t t927 = checked_index(t926, v11209.len, 350);
int32_t t928 = ((int32_t *)v11209.data)[t927];
int32_t v11431 = t928;
int32_t t929 = v11339;
int32_t t930 = v11243;
bool t931 = t929 < t930;
bool t932 = t931;
if (t932) {
int32_t t933 = v11431;
int32_t t934 = checked_index(t933, v11193.len, 351);
int32_t t935 = ((int32_t *)v11193.data)[t934];
int32_t t936 = v11339;
int32_t t937 = checked_index(t936, v11193.len, 351);
int32_t t938 = ((int32_t *)v11193.data)[t937];
bool t939 = t935 < t938;
t932 = t939; }
if (t932) {
break;
} else {
}
int32_t t940 = v11325;
int32_t t941 = checked_index(t940, v11209.len, 353);
int32_t t942 = v11431;
int32_t t943 = sub_i32(0, t942, 353);
int32_t t944 = sub_i32(t943, ((int32_t)1LL), 353);
((int32_t *)v11209.data)[t941] = t944;
int32_t t945 = v11325;
int32_t t946 = add_i32(t945, ((int32_t)1LL), 354);
v11325 = t946;
int32_t t947 = v11305;
int32_t t948 = add_i32(t947, ((int32_t)1LL), 355);
v11305 = t948;
}
int32_t t949 = v11339;
int32_t t950 = v11243;
bool t951 = t949 < t950;
if (t951) {
int32_t t952 = v11305;
int32_t t953 = sub_i32(t952, ((int32_t)1LL), 357);
v11305 = t953;
int32_t t954 = v11305;
int32_t t955 = checked_index(t954, v11209.len, 358);
int32_t t956 = v11339;
((int32_t *)v11209.data)[t955] = t956;
} else {
}
}
int32_t t957 = v11325;
return t957;
}
int32_t bfcore_layout(Array v11900, Array v11916, Array v11936) {
int32_t v11971 = ((int32_t)0LL);
int32_t v11989 = ((int32_t)1LL);
int32_t v12009 = ((int32_t)2LL);
int32_t v12028 = ((int32_t)3LL);
int32_t v12048 = ((int32_t)4LL);
int32_t v12072 = ((int32_t)5LL);
int32_t v12091 = ((int32_t)6LL);
int32_t v12109 = ((int32_t)0LL);
int32_t v12128 = ((int32_t)0LL);
int32_t v12147 = ((int32_t)0LL);
int32_t v12166 = ((int32_t)0LL);
int32_t v12182 = ((int32_t)0LL);
int32_t t958 = v11916.len;
int32_t t959 = t958;
for (int32_t v12201 = ((int32_t)0LL); v12201 < t959; ++v12201) {
int32_t t960 = v12201;
int32_t t961 = mul_i32(((int32_t)2LL), t960, 378);
int32_t t962 = checked_index(t961, v11900.len, 378);
int32_t t963 = ((int32_t *)v11900.data)[t962];
int32_t v12239 = t963;
int32_t t964 = v12201;
int32_t t965 = mul_i32(((int32_t)2LL), t964, 379);
int32_t t966 = add_i32(t965, ((int32_t)1LL), 379);
int32_t t967 = checked_index(t966, v11900.len, 379);
int32_t t968 = ((int32_t *)v11900.data)[t967];
int32_t v12272 = t968;
int32_t v12311 = ((int32_t)0LL);
int32_t t969 = v12272;
bool t970 = t969 >= ((int32_t)0LL);
bool t971 = t970;
if (t971) {
int32_t t972 = v12109;
bool t973 = t972 == ((int32_t)0LL);
t971 = t973; }
if (t971) {
int32_t t974 = v12182;
bool t975 = t974 == ((int32_t)1LL);
if (t975) {
int32_t t976 = v12239;
bool t977 = t976 == ((int32_t)0LL);
bool t978 = t977;
if (!t978) {
int32_t t979 = v12272;
int32_t t980 = v12147;
bool t981 = t979 <= t980;
t978 = t981; }
if (t978) {
int32_t t982 = checked_index(((int32_t)0LL), v11916.len, 384);
int32_t t983 = v12201;
((int32_t *)v11916.data)[t982] = t983;
return ((int32_t)1LL);
} else {
}
int32_t t984 = v12166;
int32_t t985 = checked_index(t984, v11936.len, 386);
int32_t t986 = v12128;
((int32_t *)v11936.data)[t985] = t986;
int32_t t987 = v12166;
int32_t t988 = add_i32(t987, ((int32_t)1LL), 387);
int32_t t989 = checked_index(t988, v11936.len, 387);
int32_t t990 = v12147;
((int32_t *)v11936.data)[t989] = t990;
int32_t t991 = v12166;
int32_t t992 = add_i32(t991, ((int32_t)2LL), 388);
int32_t t993 = checked_index(t992, v11936.len, 388);
int32_t t994 = v12272;
((int32_t *)v11936.data)[t993] = t994;
int32_t t995 = v12166;
int32_t t996 = add_i32(t995, ((int32_t)3LL), 389);
v12166 = t996;
v12311 = ((int32_t)-1LL);
} else {
int32_t t997 = v12182;
bool t998 = t997 != ((int32_t)0LL);
bool t999 = t998;
if (t999) {
int32_t t1000 = v12182;
bool t1001 = t1000 != ((int32_t)2LL);
t999 = t1001; }
bool t1002 = t999;
if (t1002) {
int32_t t1003 = v12182;
bool t1004 = t1003 != ((int32_t)3LL);
t1002 = t1004; }
bool t1005 = t1002;
if (t1005) {
int32_t t1006 = v12182;
bool t1007 = t1006 != ((int32_t)4LL);
t1005 = t1007; }
bool t1008 = t1005;
if (t1008) {
int32_t t1009 = v12239;
bool t1010 = t1009 != ((int32_t)2LL);
t1008 = t1010; }
if (t1008) {
v12311 = ((int32_t)1LL);
} else {
}
for (;;) {
int32_t t1011 = v12166;
bool t1012 = t1011 > ((int32_t)0LL);
bool t1013 = t1012;
if (t1013) {
int32_t t1014 = v12166;
int32_t t1015 = sub_i32(t1014, ((int32_t)3LL), 394);
int32_t t1016 = checked_index(t1015, v11936.len, 394);
int32_t t1017 = ((int32_t *)v11936.data)[t1016];
int32_t t1018 = v12128;
bool t1019 = t1017 == t1018;
t1013 = t1019; }
if (!(t1013)) break;
int32_t t1020 = v12239;
bool t1021 = t1020 != ((int32_t)0LL);
bool t1022 = t1021;
if (t1022) {
int32_t t1023 = v12272;
int32_t t1024 = v12166;
int32_t t1025 = sub_i32(t1024, ((int32_t)1LL), 395);
int32_t t1026 = checked_index(t1025, v11936.len, 395);
int32_t t1027 = ((int32_t *)v11936.data)[t1026];
bool t1028 = t1023 >= t1027;
t1022 = t1028; }
if (t1022) {
break;
} else {
}
int32_t t1029 = v12239;
bool t1030 = t1029 != ((int32_t)0LL);
bool t1031 = t1030;
if (t1031) {
int32_t t1032 = v12272;
int32_t t1033 = v12166;
int32_t t1034 = sub_i32(t1033, ((int32_t)2LL), 397);
int32_t t1035 = checked_index(t1034, v11936.len, 397);
int32_t t1036 = ((int32_t *)v11936.data)[t1035];
bool t1037 = t1032 > t1036;
t1031 = t1037; }
if (t1031) {
int32_t t1038 = checked_index(((int32_t)0LL), v11916.len, 398);
int32_t t1039 = v12201;
((int32_t *)v11916.data)[t1038] = t1039;
return ((int32_t)2LL);
} else {
}
int32_t t1040 = v12166;
int32_t t1041 = sub_i32(t1040, ((int32_t)3LL), 400);
v12166 = t1041;
int32_t t1042 = v12311;
int32_t t1043 = add_i32(t1042, ((int32_t)2LL), 401);
v12311 = t1043;
}
int32_t t1044 = v12239;
bool t1045 = t1044 != ((int32_t)0LL);
if (t1045) {
int32_t t1046 = v12166;
bool t1047 = t1046 > ((int32_t)0LL);
bool t1048 = t1047;
if (t1048) {
int32_t t1049 = v12166;
int32_t t1050 = sub_i32(t1049, ((int32_t)3LL), 403);
int32_t t1051 = checked_index(t1050, v11936.len, 403);
int32_t t1052 = ((int32_t *)v11936.data)[t1051];
int32_t t1053 = v12128;
bool t1054 = t1052 == t1053;
t1048 = t1054; }
bool v13218 = t1048;
bool t1055 = v13218;
bool t1056 = t1055;
if (t1056) {
int32_t t1057 = v12166;
int32_t t1058 = sub_i32(t1057, ((int32_t)1LL), 404);
int32_t t1059 = checked_index(t1058, v11936.len, 404);
int32_t t1060 = ((int32_t *)v11936.data)[t1059];
int32_t t1061 = v12272;
bool t1062 = t1060 != t1061;
t1056 = t1062; }
bool t1063 = t1056;
if (!t1063) {
bool t1064 = v13218;
bool t1065 = !(t1064);
bool t1066 = t1065;
if (t1066) {
int32_t t1067 = v12128;
bool t1068 = t1067 == ((int32_t)0LL);
t1066 = t1068; }
bool t1069 = t1066;
if (t1069) {
int32_t t1070 = v12272;
bool t1071 = t1070 != ((int32_t)0LL);
t1069 = t1071; }
t1063 = t1069; }
if (t1063) {
int32_t t1072 = checked_index(((int32_t)0LL), v11916.len, 405);
int32_t t1073 = v12201;
((int32_t *)v11916.data)[t1072] = t1073;
return ((int32_t)3LL);
} else {
}
} else {
}
}
int32_t t1074 = v12272;
v12147 = t1074;
} else {
}
int32_t t1075 = v12239;
bool t1076 = t1075 == ((int32_t)5LL);
if (t1076) {
int32_t t1077 = v12109;
int32_t t1078 = add_i32(t1077, ((int32_t)1LL), 409);
v12109 = t1078;
} else {
int32_t t1079 = v12239;
bool t1080 = t1079 == ((int32_t)6LL);
bool t1081 = t1080;
if (t1081) {
int32_t t1082 = v12109;
bool t1083 = t1082 > ((int32_t)0LL);
t1081 = t1083; }
if (t1081) {
int32_t t1084 = v12109;
int32_t t1085 = sub_i32(t1084, ((int32_t)1LL), 411);
v12109 = t1085;
} else {
int32_t t1086 = v12239;
bool t1087 = t1086 == ((int32_t)2LL);
if (t1087) {
int32_t t1088 = v12128;
int32_t t1089 = add_i32(t1088, ((int32_t)1LL), 413);
v12128 = t1089;
} else {
int32_t t1090 = v12239;
bool t1091 = t1090 == ((int32_t)3LL);
if (t1091) {
int32_t t1092 = v12166;
bool t1093 = t1092 > ((int32_t)0LL);
bool t1094 = t1093;
if (t1094) {
int32_t t1095 = v12166;
int32_t t1096 = sub_i32(t1095, ((int32_t)3LL), 415);
int32_t t1097 = checked_index(t1096, v11936.len, 415);
int32_t t1098 = ((int32_t *)v11936.data)[t1097];
int32_t t1099 = v12128;
bool t1100 = t1098 == t1099;
t1094 = t1100; }
if (t1094) {
int32_t t1101 = checked_index(((int32_t)0LL), v11916.len, 416);
int32_t t1102 = v12201;
((int32_t *)v11916.data)[t1101] = t1102;
return ((int32_t)4LL);
} else {
}
int32_t t1103 = v12128;
bool t1104 = t1103 > ((int32_t)0LL);
if (t1104) {
int32_t t1105 = v12128;
int32_t t1106 = sub_i32(t1105, ((int32_t)1LL), 419);
v12128 = t1106;
} else {
}
} else {
}
}
}
}
int32_t t1107 = v12201;
int32_t t1108 = v12311;
((int32_t *)v11916.data)[t1107] = t1108;
int32_t t1109 = v12239;
v12182 = t1109;
}
return ((int32_t)0LL);
}
int32_t bfcore_assemble(Array v14017, Array v14032, int32_t v14048, Array v14059) {
int32_t v14093 = ((int32_t)0LL);
int32_t t1110 = v14032.len;
int32_t t1111 = t1110;
for (int32_t v14107 = ((int32_t)0LL); v14107 < t1111; ++v14107) {
int32_t t1112 = v14107;
int32_t t1113 = ((int32_t *)v14032.data)[t1112];
int32_t v14145 = t1113;
int32_t t1114 = v14048;
int32_t v14175 = t1114;
int32_t t1115 = v14048;
int32_t v14198 = t1115;
int32_t t1116 = v14107;
int32_t t1117 = mul_i32(t1116, ((int32_t)2LL), 432);
int32_t t1118 = v14017.len;
bool t1119 = t1117 < t1118;
if (t1119) {
int32_t t1120 = v14107;
int32_t t1121 = mul_i32(((int32_t)2LL), t1120, 433);
int32_t t1122 = checked_index(t1121, v14017.len, 433);
int32_t t1123 = ((int32_t *)v14017.data)[t1122];
v14175 = t1123;
int32_t t1124 = v14107;
int32_t t1125 = mul_i32(((int32_t)2LL), t1124, 434);
int32_t t1126 = add_i32(t1125, ((int32_t)1LL), 434);
int32_t t1127 = checked_index(t1126, v14017.len, 434);
int32_t t1128 = ((int32_t *)v14017.data)[t1127];
v14198 = t1128;
} else {
}
int32_t t1129 = v14145;
bool t1130 = t1129 < ((int32_t)0LL);
if (t1130) {
int32_t t1131 = v14093;
int32_t t1132 = sub_i32(t1131, ((int32_t)1LL), 436);
int32_t t1133 = checked_index(t1132, v14059.len, 436);
((int32_t *)v14059.data)[t1133] = ((int32_t)-1LL);
} else {
int32_t t1134 = v14145;
int32_t t1135 = rem_i32(t1134, ((int32_t)2LL), 438);
bool t1136 = t1135 == ((int32_t)1LL);
if (t1136) {
int32_t t1137 = v14093;
int32_t t1138 = checked_index(t1137, v14059.len, 439);
int32_t t1139 = v14107;
int32_t t1140 = mul_i32(t1139, ((int32_t)2LL), 439);
int32_t t1141 = sub_i32(t1140, ((int32_t)1LL), 439);
int32_t t1142 = checked_index(t1141, v14017.len, 439);
int32_t t1143 = ((int32_t *)v14017.data)[t1142];
((int32_t *)v14059.data)[t1138] = t1143;
int32_t t1144 = v14093;
int32_t t1145 = add_i32(t1144, ((int32_t)1LL), 440);
int32_t t1146 = checked_index(t1145, v14059.len, 440);
((int32_t *)v14059.data)[t1146] = ((int32_t)-2LL);
int32_t t1147 = v14093;
int32_t t1148 = add_i32(t1147, ((int32_t)2LL), 441);
v14093 = t1148;
} else {
}
int32_t t1149 = v14145;
int32_t t1150 = div_i32(t1149, ((int32_t)2LL), 442);
int32_t v14528 = t1150;
for (;;) {
int32_t t1151 = v14528;
bool t1152 = t1151 > ((int32_t)0LL);
if (!(t1152)) break;
int32_t t1153 = v14093;
int32_t t1154 = checked_index(t1153, v14059.len, 444);
int32_t t1155 = v14175;
((int32_t *)v14059.data)[t1154] = t1155;
int32_t t1156 = v14093;
int32_t t1157 = add_i32(t1156, ((int32_t)1LL), 445);
int32_t t1158 = checked_index(t1157, v14059.len, 445);
((int32_t *)v14059.data)[t1158] = ((int32_t)-3LL);
int32_t t1159 = v14093;
int32_t t1160 = add_i32(t1159, ((int32_t)2LL), 446);
v14093 = t1160;
int32_t t1161 = v14528;
int32_t t1162 = sub_i32(t1161, ((int32_t)1LL), 447);
v14528 = t1162;
}
}
int32_t t1163 = v14093;
int32_t t1164 = checked_index(t1163, v14059.len, 448);
int32_t t1165 = v14175;
((int32_t *)v14059.data)[t1164] = t1165;
int32_t t1166 = v14093;
int32_t t1167 = add_i32(t1166, ((int32_t)1LL), 449);
int32_t t1168 = checked_index(t1167, v14059.len, 449);
int32_t t1169 = v14198;
((int32_t *)v14059.data)[t1168] = t1169;
int32_t t1170 = v14093;
int32_t t1171 = add_i32(t1170, ((int32_t)2LL), 450);
v14093 = t1171;
}
int32_t t1172 = v14093;
return t1172;
}
int32_t bfcore_api(Array v14917, Array v14927, Array v14942) {
int32_t v14974 = ((int32_t)0LL);
int32_t v14988 = ((int32_t)0LL);
int32_t v15002 = ((int32_t)0LL);
for (;;) {
int32_t t1173 = v14974;
int32_t t1174 = v14927.len;
bool t1175 = t1173 < t1174;
if (!(t1175)) break;
int32_t t1176 = v14974;
int32_t t1177 = checked_index(t1176, v14927.len, 460);
int32_t t1178 = ((int32_t *)v14927.data)[t1177];
int32_t v15056 = t1178;
int32_t t1179 = v14974;
int32_t t1180 = add_i32(t1179, ((int32_t)1LL), 461);
int32_t t1181 = checked_index(t1180, v14927.len, 461);
int32_t t1182 = ((int32_t *)v14927.data)[t1181];
int32_t v15081 = t1182;
int32_t t1183 = v15056;
int32_t t1184 = bf_text_octet(v14917, t1183, 462);
int32_t v15110 = t1184;
int32_t t1185 = v15110;
bool t1186 = t1185 == ((int32_t)123LL);
if (t1186) {
int32_t t1187 = v15002;
int32_t t1188 = add_i32(t1187, ((int32_t)1LL), 464);
v15002 = t1188;
} else {
int32_t t1189 = v15110;
bool t1190 = t1189 == ((int32_t)125LL);
if (t1190) {
int32_t t1191 = v15002;
int32_t t1192 = sub_i32(t1191, ((int32_t)1LL), 466);
v15002 = t1192;
} else {
}
}
int32_t v15233 = ((int32_t)0LL);
int32_t t1193 = v15002;
bool t1194 = t1193 == ((int32_t)0LL);
if (t1194) {
int32_t t1195 = v15110;
bool t1196 = t1195 == ((int32_t)102LL);
bool t1197 = t1196;
if (t1197) {
int32_t t1198 = v15081;
int32_t t1199 = v15056;
int32_t t1200 = add_i32(t1199, ((int32_t)2LL), 469);
bool t1201 = t1198 == t1200;
t1197 = t1201; }
bool t1202 = t1197;
if (t1202) {
int32_t t1203 = v15056;
int32_t t1204 = add_i32(t1203, ((int32_t)1LL), 469);
int32_t t1205 = bf_text_octet(v14917, t1204, 469);
bool t1206 = t1205 == ((int32_t)110LL);
t1202 = t1206; }
if (t1202) {
v15233 = ((int32_t)1LL);
} else {
int32_t t1207 = v15110;
bool t1208 = t1207 == ((int32_t)115LL);
bool t1209 = t1208;
if (t1209) {
int32_t t1210 = v15081;
int32_t t1211 = v15056;
int32_t t1212 = add_i32(t1211, ((int32_t)6LL), 471);
bool t1213 = t1210 == t1212;
t1209 = t1213; }
bool t1214 = t1209;
if (t1214) {
int32_t t1215 = v15056;
int32_t t1216 = add_i32(t1215, ((int32_t)1LL), 471);
int32_t t1217 = bf_text_octet(v14917, t1216, 471);
bool t1218 = t1217 == ((int32_t)116LL);
t1214 = t1218; }
bool t1219 = t1214;
if (t1219) {
int32_t t1220 = v15056;
int32_t t1221 = add_i32(t1220, ((int32_t)2LL), 471);
int32_t t1222 = bf_text_octet(v14917, t1221, 471);
bool t1223 = t1222 == ((int32_t)114LL);
t1219 = t1223; }
bool t1224 = t1219;
if (t1224) {
int32_t t1225 = v15056;
int32_t t1226 = add_i32(t1225, ((int32_t)3LL), 471);
int32_t t1227 = bf_text_octet(v14917, t1226, 471);
bool t1228 = t1227 == ((int32_t)117LL);
t1224 = t1228; }
bool t1229 = t1224;
if (t1229) {
int32_t t1230 = v15056;
int32_t t1231 = add_i32(t1230, ((int32_t)4LL), 471);
int32_t t1232 = bf_text_octet(v14917, t1231, 471);
bool t1233 = t1232 == ((int32_t)99LL);
t1229 = t1233; }
bool t1234 = t1229;
if (t1234) {
int32_t t1235 = v15056;
int32_t t1236 = add_i32(t1235, ((int32_t)5LL), 471);
int32_t t1237 = bf_text_octet(v14917, t1236, 471);
bool t1238 = t1237 == ((int32_t)116LL);
t1234 = t1238; }
if (t1234) {
v15233 = ((int32_t)2LL);
} else {
int32_t t1239 = v15110;
bool t1240 = t1239 == ((int32_t)101LL);
bool t1241 = t1240;
if (t1241) {
int32_t t1242 = v15081;
int32_t t1243 = v15056;
int32_t t1244 = add_i32(t1243, ((int32_t)4LL), 473);
bool t1245 = t1242 == t1244;
t1241 = t1245; }
bool t1246 = t1241;
if (t1246) {
int32_t t1247 = v15056;
int32_t t1248 = add_i32(t1247, ((int32_t)1LL), 473);
int32_t t1249 = bf_text_octet(v14917, t1248, 473);
bool t1250 = t1249 == ((int32_t)110LL);
t1246 = t1250; }
bool t1251 = t1246;
if (t1251) {
int32_t t1252 = v15056;
int32_t t1253 = add_i32(t1252, ((int32_t)2LL), 473);
int32_t t1254 = bf_text_octet(v14917, t1253, 473);
bool t1255 = t1254 == ((int32_t)117LL);
t1251 = t1255; }
bool t1256 = t1251;
if (t1256) {
int32_t t1257 = v15056;
int32_t t1258 = add_i32(t1257, ((int32_t)3LL), 473);
int32_t t1259 = bf_text_octet(v14917, t1258, 473);
bool t1260 = t1259 == ((int32_t)109LL);
t1256 = t1260; }
if (t1256) {
v15233 = ((int32_t)3LL);
} else {
}
}
}
} else {
}
int32_t t1261 = v15233;
bool t1262 = t1261 != ((int32_t)0LL);
if (t1262) {
int32_t t1263 = v15081;
int32_t v15760 = t1263;
int32_t t1264 = v14974;
int32_t t1265 = add_i32(t1264, ((int32_t)2LL), 477);
int32_t v15784 = t1265;
for (;;) {
int32_t t1266 = v15784;
int32_t t1267 = v14927.len;
bool t1268 = t1266 < t1267;
if (!(t1268)) break;
int32_t t1269 = v15784;
int32_t t1270 = checked_index(t1269, v14927.len, 479);
int32_t t1271 = ((int32_t *)v14927.data)[t1270];
int32_t v15853 = t1271;
int32_t t1272 = v15784;
int32_t t1273 = add_i32(t1272, ((int32_t)1LL), 480);
int32_t t1274 = checked_index(t1273, v14927.len, 480);
int32_t t1275 = ((int32_t *)v14927.data)[t1274];
int32_t v15887 = t1275;
int32_t t1276 = v15853;
int32_t t1277 = bf_text_octet(v14917, t1276, 481);
bool t1278 = t1277 == ((int32_t)123LL);
if (t1278) {
break;
} else {
}
int32_t t1279 = v15853;
int32_t t1280 = bf_text_octet(v14917, t1279, 483);
bool t1281 = t1280 == ((int32_t)58LL);
bool t1282 = t1281;
if (t1282) {
int32_t t1283 = v15887;
int32_t t1284 = v15853;
int32_t t1285 = add_i32(t1284, ((int32_t)1LL), 483);
bool t1286 = t1283 == t1285;
t1282 = t1286; }
if (t1282) {
int32_t t1287 = v15887;
int32_t v16054 = t1287;
for (;;) {
int32_t t1288 = v16054;
int32_t t1289 = bf_text_length(v14917, 485);
bool t1290 = t1288 < t1289;
bool t1291 = t1290;
if (t1291) {
int32_t t1292 = v16054;
int32_t t1293 = bf_text_octet(v14917, t1292, 485);
bool t1294 = t1293 == ((int32_t)32LL);
bool t1295 = t1294;
if (!t1295) {
int32_t t1296 = v16054;
int32_t t1297 = bf_text_octet(v14917, t1296, 485);
bool t1298 = t1297 == ((int32_t)9LL);
t1295 = t1298; }
t1291 = t1295; }
if (!(t1291)) break;
int32_t t1299 = v16054;
int32_t t1300 = add_i32(t1299, ((int32_t)1LL), 486);
v16054 = t1300;
}
int32_t t1301 = v16054;
int32_t t1302 = bf_text_length(v14917, 487);
bool t1303 = t1301 == t1302;
bool t1304 = t1303;
if (!t1304) {
int32_t t1305 = v16054;
int32_t t1306 = bf_text_octet(v14917, t1305, 487);
bool t1307 = t1306 == ((int32_t)10LL);
t1304 = t1307; }
bool t1308 = t1304;
if (!t1308) {
int32_t t1309 = v16054;
int32_t t1310 = bf_text_octet(v14917, t1309, 487);
bool t1311 = t1310 == ((int32_t)13LL);
t1308 = t1311; }
bool t1312 = t1308;
if (!t1312) {
int32_t t1313 = v16054;
int32_t t1314 = bf_text_octet(v14917, t1313, 487);
bool t1315 = t1314 == ((int32_t)47LL);
t1312 = t1315; }
if (t1312) {
break;
} else {
}
} else {
}
int32_t t1316 = v15887;
v15760 = t1316;
int32_t t1317 = v15784;
int32_t t1318 = add_i32(t1317, ((int32_t)2LL), 490);
v15784 = t1318;
}
int32_t t1319 = v14988;
int32_t t1320 = checked_index(t1319, v14942.len, 491);
int32_t t1321 = v15233;
((int32_t *)v14942.data)[t1320] = t1321;
int32_t t1322 = v14988;
int32_t t1323 = add_i32(t1322, ((int32_t)1LL), 492);
int32_t t1324 = checked_index(t1323, v14942.len, 492);
int32_t t1325 = v15056;
((int32_t *)v14942.data)[t1324] = t1325;
int32_t t1326 = v14988;
int32_t t1327 = add_i32(t1326, ((int32_t)2LL), 493);
int32_t t1328 = checked_index(t1327, v14942.len, 493);
int32_t t1329 = v15760;
((int32_t *)v14942.data)[t1328] = t1329;
int32_t t1330 = v14988;
int32_t t1331 = add_i32(t1330, ((int32_t)3LL), 494);
v14988 = t1331;
} else {
}
int32_t t1332 = v14974;
int32_t t1333 = add_i32(t1332, ((int32_t)2LL), 495);
v14974 = t1333;
}
int32_t t1334 = v14988;
return t1334;
}
