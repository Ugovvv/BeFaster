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
int32_t bfcore_overlap(Array v9565, Array v9576, int32_t v9587);
int32_t bfcore_loan(Array v10120, Array v10133, Array v10146, int32_t v10166, int32_t v10178, int32_t v10190, Array v10206, Array v10221);
int32_t bfcore_binary_rule(const char * v11576, int32_t v11585);
int32_t bfcore_postfix(Array v12138, Array v12154);
int32_t bfcore_layout(Array v12845, Array v12861, Array v12881);
int32_t bfcore_assemble(Array v14962, Array v14977, int32_t v14993, Array v15004);
int32_t bfcore_type_order(Array v16011, Array v16030, Array v16045);
int32_t bfcore_declaration(Array v17405, int32_t v17421, Array v17432);
int32_t bfcore_api(Array v19630, Array v19640, Array v19655);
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
int32_t bfcore_overlap(Array v9565, Array v9576, int32_t v9587) {
int32_t t787 = checked_index(((int32_t)0LL), v9565.len, 296);
int32_t t788 = ((int32_t *)v9565.data)[t787];
int32_t v9614 = t788;
int32_t t789 = v9587;
int32_t t790 = checked_index(t789, v9576.len, 297);
int32_t t791 = ((int32_t *)v9576.data)[t790];
int32_t v9631 = t791;
int32_t t792 = v9614;
bool t793 = t792 == ((int32_t)0LL);
bool t794 = t793;
if (!t794) {
int32_t t795 = v9631;
bool t796 = t795 == ((int32_t)0LL);
t794 = t796; }
if (t794) {
return ((int32_t)1LL);
} else {
}
int32_t t797 = v9614;
bool t798 = t797 == ((int32_t)-1LL);
bool t799 = t798;
if (t799) {
int32_t t800 = v9631;
bool t801 = t800 == ((int32_t)-1LL);
t799 = t801; }
if (t799) {
int32_t t802 = checked_index(((int32_t)1LL), v9565.len, 301);
int32_t t803 = ((int32_t *)v9565.data)[t802];
int32_t t804 = checked_index(((int32_t)2LL), v9565.len, 301);
int32_t t805 = ((int32_t *)v9565.data)[t804];
bool t806 = t803 == t805;
bool t807 = t806;
if (!t807) {
int32_t t808 = v9587;
int32_t t809 = add_i32(t808, ((int32_t)1LL), 301);
int32_t t810 = checked_index(t809, v9576.len, 301);
int32_t t811 = ((int32_t *)v9576.data)[t810];
int32_t t812 = v9587;
int32_t t813 = add_i32(t812, ((int32_t)2LL), 301);
int32_t t814 = checked_index(t813, v9576.len, 301);
int32_t t815 = ((int32_t *)v9576.data)[t814];
bool t816 = t811 == t815;
t807 = t816; }
if (t807) {
return ((int32_t)0LL);
} else {
}
int32_t t817 = checked_index(((int32_t)2LL), v9565.len, 303);
int32_t t818 = ((int32_t *)v9565.data)[t817];
int32_t t819 = v9587;
int32_t t820 = add_i32(t819, ((int32_t)1LL), 303);
int32_t t821 = checked_index(t820, v9576.len, 303);
int32_t t822 = ((int32_t *)v9576.data)[t821];
bool t823 = t818 <= t822;
bool t824 = t823;
if (!t824) {
int32_t t825 = v9587;
int32_t t826 = add_i32(t825, ((int32_t)2LL), 303);
int32_t t827 = checked_index(t826, v9576.len, 303);
int32_t t828 = ((int32_t *)v9576.data)[t827];
int32_t t829 = checked_index(((int32_t)1LL), v9565.len, 303);
int32_t t830 = ((int32_t *)v9565.data)[t829];
bool t831 = t828 <= t830;
t824 = t831; }
if (t824) {
return ((int32_t)0LL);
} else {
}
return ((int32_t)1LL);
} else {
}
int32_t t832 = v9614;
bool t833 = t832 < ((int32_t)0LL);
bool t834 = t833;
if (!t834) {
int32_t t835 = v9631;
bool t836 = t835 < ((int32_t)0LL);
t834 = t836; }
if (t834) {
return ((int32_t)1LL);
} else {
}
int32_t v9924 = ((int32_t)1LL);
for (;;) {
int32_t t837 = v9924;
int32_t t838 = v9614;
bool t839 = t837 <= t838;
bool t840 = t839;
if (t840) {
int32_t t841 = v9924;
int32_t t842 = v9631;
bool t843 = t841 <= t842;
t840 = t843; }
if (!(t840)) break;
int32_t t844 = v9924;
int32_t t845 = checked_index(t844, v9565.len, 310);
int32_t t846 = ((int32_t *)v9565.data)[t845];
int32_t t847 = v9587;
int32_t t848 = v9924;
int32_t t849 = add_i32(t847, t848, 310);
int32_t t850 = checked_index(t849, v9576.len, 310);
int32_t t851 = ((int32_t *)v9576.data)[t850];
bool t852 = t846 != t851;
if (t852) {
return ((int32_t)0LL);
} else {
}
int32_t t853 = v9924;
int32_t t854 = add_i32(t853, ((int32_t)1LL), 312);
v9924 = t854;
}
return ((int32_t)1LL);
}
int32_t bfcore_loan(Array v10120, Array v10133, Array v10146, int32_t v10166, int32_t v10178, int32_t v10190, Array v10206, Array v10221) {
int32_t t855 = v10146.len;
int32_t v10251 = t855;
bool v10280 = true;
for (;;) {
bool t856 = v10280;
if (!(t856)) break;
v10280 = false;
int32_t t857 = v10251;
int32_t t858 = t857;
for (int32_t v10350 = ((int32_t)0LL); v10350 < t858; ++v10350) {
int32_t t859 = v10251;
int32_t t860 = v10350;
int32_t t861 = sub_i32(t859, t860, 322);
int32_t t862 = sub_i32(t861, ((int32_t)1LL), 322);
int32_t v10382 = t862;
int32_t t863 = v10382;
int32_t t864 = checked_index(t863, v10146.len, 323);
int32_t t865 = ((int32_t *)v10146.data)[t864];
bool t866 = t865 == ((int32_t)0LL);
if (t866) {
continue;
} else {
}
int32_t t867 = v10382;
int32_t t868 = mul_i32(t867, ((int32_t)4LL), 325);
int32_t v10469 = t868;
int32_t t869 = v10469;
int32_t t870 = add_i32(t869, ((int32_t)2LL), 326);
int32_t t871 = checked_index(t870, v10120.len, 326);
int32_t t872 = ((int32_t *)v10120.data)[t871];
int32_t v10495 = t872;
int32_t t873 = v10469;
int32_t t874 = add_i32(t873, ((int32_t)3LL), 327);
int32_t t875 = checked_index(t874, v10120.len, 327);
int32_t t876 = ((int32_t *)v10120.data)[t875];
int32_t v10526 = t876;
int32_t t877 = v10495;
bool t878 = t877 >= ((int32_t)0LL);
bool t879 = t878;
if (t879) {
int32_t t880 = v10495;
int32_t t881 = checked_index(t880, v10146.len, 328);
int32_t t882 = ((int32_t *)v10146.data)[t881];
bool t883 = t882 == ((int32_t)2LL);
t879 = t883; }
bool t884 = t879;
if (!t884) {
int32_t t885 = v10526;
bool t886 = t885 >= ((int32_t)0LL);
bool t887 = t886;
if (t887) {
int32_t t888 = v10526;
int32_t t889 = checked_index(t888, v10146.len, 328);
int32_t t890 = ((int32_t *)v10146.data)[t889];
bool t891 = t890 == ((int32_t)2LL);
t887 = t891; }
t884 = t887; }
bool v10557 = t884;
int32_t t892 = v10469;
int32_t t893 = add_i32(t892, ((int32_t)1LL), 329);
int32_t t894 = checked_index(t893, v10120.len, 329);
int32_t t895 = ((int32_t *)v10120.data)[t894];
int32_t v10639 = t895;
for (;;) {
int32_t t896 = v10639;
int32_t t897 = v10469;
int32_t t898 = checked_index(t897, v10120.len, 330);
int32_t t899 = ((int32_t *)v10120.data)[t898];
bool t900 = t896 > t899;
if (!(t900)) break;
int32_t t901 = v10639;
int32_t t902 = sub_i32(t901, ((int32_t)4LL), 331);
v10639 = t902;
int32_t t903 = v10639;
int32_t t904 = checked_index(t903, v10133.len, 332);
int32_t t905 = ((int32_t *)v10133.data)[t904];
int32_t v10727 = t905;
int32_t t906 = v10639;
int32_t t907 = add_i32(t906, ((int32_t)1LL), 333);
int32_t t908 = checked_index(t907, v10133.len, 333);
int32_t t909 = ((int32_t *)v10133.data)[t908];
int32_t v10759 = t909;
int32_t t910 = v10727;
bool t911 = t910 == ((int32_t)5LL);
bool t912 = t911;
if (t912) {
int32_t t913 = v10759;
int32_t t914 = v10166;
bool t915 = t913 == t914;
t912 = t915; }
if (t912) {
v10557 = false;
} else {
int32_t t916 = v10727;
bool t917 = t916 == ((int32_t)6LL);
if (t917) {
int32_t t918 = v10759;
int32_t t919 = v10166;
bool t920 = t918 == t919;
if (t920) {
v10557 = true;
} else {
bool t921 = v10557;
bool t922 = t921;
if (t922) {
int32_t t923 = v10759;
int32_t t924 = v10178;
bool t925 = t923 == t924;
t922 = t925; }
if (t922) {
int32_t t926 = v10639;
int32_t t927 = add_i32(t926, ((int32_t)2LL), 340);
int32_t t928 = checked_index(t927, v10133.len, 340);
int32_t t929 = ((int32_t *)v10133.data)[t928];
int32_t v11033 = t929;
int32_t t930 = v11033;
bool t931 = t930 < ((int32_t)0LL);
bool v11078 = t931;
bool t932 = v11078;
if (t932) {
int32_t t933 = v11033;
int32_t t934 = sub_i32(0, t933, 343);
int32_t t935 = sub_i32(t934, ((int32_t)1LL), 343);
v11033 = t935;
} else {
}
int32_t t936 = v10190;
bool t937 = t936 == ((int32_t)1LL);
bool t938 = t937;
if (!t938) {
bool t939 = v11078;
t938 = t939; }
bool t940 = t938;
if (t940) {
int32_t t941 = v11033;
int32_t t942 = bfcore_overlap(v10221, v10206, t941);
bool t943 = t942 == ((int32_t)1LL);
t940 = t943; }
if (t940) {
int32_t t944 = v10639;
int32_t t945 = add_i32(t944, ((int32_t)3LL), 345);
int32_t t946 = checked_index(t945, v10133.len, 345);
int32_t t947 = ((int32_t *)v10133.data)[t946];
return t947;
} else {
}
} else {
}
}
} else {
}
}
}
bool t948 = v10557;
bool t949 = t948;
if (t949) {
int32_t t950 = v10382;
int32_t t951 = checked_index(t950, v10146.len, 346);
int32_t t952 = ((int32_t *)v10146.data)[t951];
bool t953 = t952 != ((int32_t)2LL);
t949 = t953; }
if (t949) {
int32_t t954 = v10382;
int32_t t955 = checked_index(t954, v10146.len, 347);
((int32_t *)v10146.data)[t955] = ((int32_t)2LL);
v10280 = true;
} else {
}
}
}
return ((int32_t)-1LL);
}
int32_t bfcore_binary_rule(const char * v11576, int32_t v11585) {
bool t956 = strcmp(v11576, "\075\075") == 0;
bool t957 = t956;
if (!t957) {
bool t958 = strcmp(v11576, "\041\075") == 0;
t957 = t958; }
if (t957) {
int32_t t959 = v11585;
bool t960 = t959 != ((int32_t)5LL);
if (t960) {
return ((int32_t)1LL);
} else {
}
} else {
bool t961 = strcmp(v11576, "\046\046") == 0;
bool t962 = t961;
if (!t962) {
bool t963 = strcmp(v11576, "\174\174") == 0;
t962 = t963; }
if (t962) {
int32_t t964 = v11585;
bool t965 = t964 == ((int32_t)3LL);
if (t965) {
return ((int32_t)1LL);
} else {
}
} else {
int32_t t966 = v11585;
bool t967 = t966 == ((int32_t)1LL);
bool t968 = t967;
if (!t968) {
int32_t t969 = v11585;
bool t970 = t969 == ((int32_t)2LL);
t968 = t970; }
if (t968) {
bool t971 = strcmp(v11576, "\074") == 0;
bool t972 = t971;
if (!t972) {
bool t973 = strcmp(v11576, "\076") == 0;
t972 = t973; }
bool t974 = t972;
if (!t974) {
bool t975 = strcmp(v11576, "\074\075") == 0;
t974 = t975; }
bool t976 = t974;
if (!t976) {
bool t977 = strcmp(v11576, "\076\075") == 0;
t976 = t977; }
if (t976) {
return ((int32_t)1LL);
} else {
}
bool t978 = strcmp(v11576, "\053") == 0;
bool t979 = t978;
if (!t979) {
bool t980 = strcmp(v11576, "\055") == 0;
t979 = t980; }
bool t981 = t979;
if (!t981) {
bool t982 = strcmp(v11576, "\052") == 0;
t981 = t982; }
bool t983 = t981;
if (!t983) {
bool t984 = strcmp(v11576, "\057") == 0;
t983 = t984; }
bool t985 = t983;
if (!t985) {
bool t986 = strcmp(v11576, "\045") == 0;
bool t987 = t986;
if (t987) {
int32_t t988 = v11585;
bool t989 = t988 == ((int32_t)1LL);
t987 = t989; }
t985 = t987; }
if (t985) {
return ((int32_t)2LL);
} else {
}
} else {
}
}
}
return ((int32_t)0LL);
}
int32_t bfcore_postfix(Array v12138, Array v12154) {
int32_t t990 = v12138.len;
int32_t v12188 = t990;
int32_t t991 = v12154.len;
int32_t v12217 = t991;
int32_t t992 = v12217;
int32_t v12250 = t992;
int32_t v12270 = ((int32_t)0LL);
int32_t t993 = v12188;
int32_t t994 = t993;
bool more12284 = ((int32_t)0LL) <= t994; for (int32_t v12284=((int32_t)0LL); more12284; more12284=(v12284!=t994), v12284+=more12284) {
int32_t t995 = v12270;
int32_t t996 = checked_index(t995, v12154.len, 375);
int32_t t997 = v12284;
((int32_t *)v12154.data)[t996] = t997;
int32_t t998 = v12270;
int32_t t999 = add_i32(t998, ((int32_t)1LL), 376);
v12270 = t999;
for (;;) {
int32_t t1000 = v12250;
int32_t t1001 = v12217;
bool t1002 = t1000 < t1001;
if (!(t1002)) break;
int32_t t1003 = v12250;
int32_t t1004 = checked_index(t1003, v12154.len, 378);
int32_t t1005 = ((int32_t *)v12154.data)[t1004];
int32_t v12376 = t1005;
int32_t t1006 = v12284;
int32_t t1007 = v12188;
bool t1008 = t1006 < t1007;
bool t1009 = t1008;
if (t1009) {
int32_t t1010 = v12376;
int32_t t1011 = checked_index(t1010, v12138.len, 379);
int32_t t1012 = ((int32_t *)v12138.data)[t1011];
int32_t t1013 = v12284;
int32_t t1014 = checked_index(t1013, v12138.len, 379);
int32_t t1015 = ((int32_t *)v12138.data)[t1014];
bool t1016 = t1012 < t1015;
t1009 = t1016; }
if (t1009) {
break;
} else {
}
int32_t t1017 = v12270;
int32_t t1018 = checked_index(t1017, v12154.len, 381);
int32_t t1019 = v12376;
int32_t t1020 = sub_i32(0, t1019, 381);
int32_t t1021 = sub_i32(t1020, ((int32_t)1LL), 381);
((int32_t *)v12154.data)[t1018] = t1021;
int32_t t1022 = v12270;
int32_t t1023 = add_i32(t1022, ((int32_t)1LL), 382);
v12270 = t1023;
int32_t t1024 = v12250;
int32_t t1025 = add_i32(t1024, ((int32_t)1LL), 383);
v12250 = t1025;
}
int32_t t1026 = v12284;
int32_t t1027 = v12188;
bool t1028 = t1026 < t1027;
if (t1028) {
int32_t t1029 = v12250;
int32_t t1030 = sub_i32(t1029, ((int32_t)1LL), 385);
v12250 = t1030;
int32_t t1031 = v12250;
int32_t t1032 = checked_index(t1031, v12154.len, 386);
int32_t t1033 = v12284;
((int32_t *)v12154.data)[t1032] = t1033;
} else {
}
}
int32_t t1034 = v12270;
return t1034;
}
int32_t bfcore_layout(Array v12845, Array v12861, Array v12881) {
int32_t v12916 = ((int32_t)0LL);
int32_t v12934 = ((int32_t)1LL);
int32_t v12954 = ((int32_t)2LL);
int32_t v12973 = ((int32_t)3LL);
int32_t v12993 = ((int32_t)4LL);
int32_t v13017 = ((int32_t)5LL);
int32_t v13036 = ((int32_t)6LL);
int32_t v13054 = ((int32_t)0LL);
int32_t v13073 = ((int32_t)0LL);
int32_t v13092 = ((int32_t)0LL);
int32_t v13111 = ((int32_t)0LL);
int32_t v13127 = ((int32_t)0LL);
int32_t t1035 = v12861.len;
int32_t t1036 = t1035;
for (int32_t v13146 = ((int32_t)0LL); v13146 < t1036; ++v13146) {
int32_t t1037 = v13146;
int32_t t1038 = mul_i32(((int32_t)2LL), t1037, 406);
int32_t t1039 = checked_index(t1038, v12845.len, 406);
int32_t t1040 = ((int32_t *)v12845.data)[t1039];
int32_t v13184 = t1040;
int32_t t1041 = v13146;
int32_t t1042 = mul_i32(((int32_t)2LL), t1041, 407);
int32_t t1043 = add_i32(t1042, ((int32_t)1LL), 407);
int32_t t1044 = checked_index(t1043, v12845.len, 407);
int32_t t1045 = ((int32_t *)v12845.data)[t1044];
int32_t v13217 = t1045;
int32_t v13256 = ((int32_t)0LL);
int32_t t1046 = v13217;
bool t1047 = t1046 >= ((int32_t)0LL);
bool t1048 = t1047;
if (t1048) {
int32_t t1049 = v13054;
bool t1050 = t1049 == ((int32_t)0LL);
t1048 = t1050; }
if (t1048) {
int32_t t1051 = v13127;
bool t1052 = t1051 == ((int32_t)1LL);
if (t1052) {
int32_t t1053 = v13184;
bool t1054 = t1053 == ((int32_t)0LL);
bool t1055 = t1054;
if (!t1055) {
int32_t t1056 = v13217;
int32_t t1057 = v13092;
bool t1058 = t1056 <= t1057;
t1055 = t1058; }
if (t1055) {
int32_t t1059 = checked_index(((int32_t)0LL), v12861.len, 412);
int32_t t1060 = v13146;
((int32_t *)v12861.data)[t1059] = t1060;
return ((int32_t)1LL);
} else {
}
int32_t t1061 = v13111;
int32_t t1062 = checked_index(t1061, v12881.len, 414);
int32_t t1063 = v13073;
((int32_t *)v12881.data)[t1062] = t1063;
int32_t t1064 = v13111;
int32_t t1065 = add_i32(t1064, ((int32_t)1LL), 415);
int32_t t1066 = checked_index(t1065, v12881.len, 415);
int32_t t1067 = v13092;
((int32_t *)v12881.data)[t1066] = t1067;
int32_t t1068 = v13111;
int32_t t1069 = add_i32(t1068, ((int32_t)2LL), 416);
int32_t t1070 = checked_index(t1069, v12881.len, 416);
int32_t t1071 = v13217;
((int32_t *)v12881.data)[t1070] = t1071;
int32_t t1072 = v13111;
int32_t t1073 = add_i32(t1072, ((int32_t)3LL), 417);
v13111 = t1073;
v13256 = ((int32_t)-1LL);
} else {
int32_t t1074 = v13127;
bool t1075 = t1074 != ((int32_t)0LL);
bool t1076 = t1075;
if (t1076) {
int32_t t1077 = v13127;
bool t1078 = t1077 != ((int32_t)2LL);
t1076 = t1078; }
bool t1079 = t1076;
if (t1079) {
int32_t t1080 = v13127;
bool t1081 = t1080 != ((int32_t)3LL);
t1079 = t1081; }
bool t1082 = t1079;
if (t1082) {
int32_t t1083 = v13127;
bool t1084 = t1083 != ((int32_t)4LL);
t1082 = t1084; }
bool t1085 = t1082;
if (t1085) {
int32_t t1086 = v13184;
bool t1087 = t1086 != ((int32_t)2LL);
t1085 = t1087; }
if (t1085) {
v13256 = ((int32_t)1LL);
} else {
}
for (;;) {
int32_t t1088 = v13111;
bool t1089 = t1088 > ((int32_t)0LL);
bool t1090 = t1089;
if (t1090) {
int32_t t1091 = v13111;
int32_t t1092 = sub_i32(t1091, ((int32_t)3LL), 422);
int32_t t1093 = checked_index(t1092, v12881.len, 422);
int32_t t1094 = ((int32_t *)v12881.data)[t1093];
int32_t t1095 = v13073;
bool t1096 = t1094 == t1095;
t1090 = t1096; }
if (!(t1090)) break;
int32_t t1097 = v13184;
bool t1098 = t1097 != ((int32_t)0LL);
bool t1099 = t1098;
if (t1099) {
int32_t t1100 = v13217;
int32_t t1101 = v13111;
int32_t t1102 = sub_i32(t1101, ((int32_t)1LL), 423);
int32_t t1103 = checked_index(t1102, v12881.len, 423);
int32_t t1104 = ((int32_t *)v12881.data)[t1103];
bool t1105 = t1100 >= t1104;
t1099 = t1105; }
if (t1099) {
break;
} else {
}
int32_t t1106 = v13184;
bool t1107 = t1106 != ((int32_t)0LL);
bool t1108 = t1107;
if (t1108) {
int32_t t1109 = v13217;
int32_t t1110 = v13111;
int32_t t1111 = sub_i32(t1110, ((int32_t)2LL), 425);
int32_t t1112 = checked_index(t1111, v12881.len, 425);
int32_t t1113 = ((int32_t *)v12881.data)[t1112];
bool t1114 = t1109 > t1113;
t1108 = t1114; }
if (t1108) {
int32_t t1115 = checked_index(((int32_t)0LL), v12861.len, 426);
int32_t t1116 = v13146;
((int32_t *)v12861.data)[t1115] = t1116;
return ((int32_t)2LL);
} else {
}
int32_t t1117 = v13111;
int32_t t1118 = sub_i32(t1117, ((int32_t)3LL), 428);
v13111 = t1118;
int32_t t1119 = v13256;
int32_t t1120 = add_i32(t1119, ((int32_t)2LL), 429);
v13256 = t1120;
}
int32_t t1121 = v13184;
bool t1122 = t1121 != ((int32_t)0LL);
if (t1122) {
int32_t t1123 = v13111;
bool t1124 = t1123 > ((int32_t)0LL);
bool t1125 = t1124;
if (t1125) {
int32_t t1126 = v13111;
int32_t t1127 = sub_i32(t1126, ((int32_t)3LL), 431);
int32_t t1128 = checked_index(t1127, v12881.len, 431);
int32_t t1129 = ((int32_t *)v12881.data)[t1128];
int32_t t1130 = v13073;
bool t1131 = t1129 == t1130;
t1125 = t1131; }
bool v14163 = t1125;
bool t1132 = v14163;
bool t1133 = t1132;
if (t1133) {
int32_t t1134 = v13111;
int32_t t1135 = sub_i32(t1134, ((int32_t)1LL), 432);
int32_t t1136 = checked_index(t1135, v12881.len, 432);
int32_t t1137 = ((int32_t *)v12881.data)[t1136];
int32_t t1138 = v13217;
bool t1139 = t1137 != t1138;
t1133 = t1139; }
bool t1140 = t1133;
if (!t1140) {
bool t1141 = v14163;
bool t1142 = !(t1141);
bool t1143 = t1142;
if (t1143) {
int32_t t1144 = v13073;
bool t1145 = t1144 == ((int32_t)0LL);
t1143 = t1145; }
bool t1146 = t1143;
if (t1146) {
int32_t t1147 = v13217;
bool t1148 = t1147 != ((int32_t)0LL);
t1146 = t1148; }
t1140 = t1146; }
if (t1140) {
int32_t t1149 = checked_index(((int32_t)0LL), v12861.len, 433);
int32_t t1150 = v13146;
((int32_t *)v12861.data)[t1149] = t1150;
return ((int32_t)3LL);
} else {
}
} else {
}
}
int32_t t1151 = v13217;
v13092 = t1151;
} else {
}
int32_t t1152 = v13184;
bool t1153 = t1152 == ((int32_t)5LL);
if (t1153) {
int32_t t1154 = v13054;
int32_t t1155 = add_i32(t1154, ((int32_t)1LL), 437);
v13054 = t1155;
} else {
int32_t t1156 = v13184;
bool t1157 = t1156 == ((int32_t)6LL);
bool t1158 = t1157;
if (t1158) {
int32_t t1159 = v13054;
bool t1160 = t1159 > ((int32_t)0LL);
t1158 = t1160; }
if (t1158) {
int32_t t1161 = v13054;
int32_t t1162 = sub_i32(t1161, ((int32_t)1LL), 439);
v13054 = t1162;
} else {
int32_t t1163 = v13184;
bool t1164 = t1163 == ((int32_t)2LL);
if (t1164) {
int32_t t1165 = v13073;
int32_t t1166 = add_i32(t1165, ((int32_t)1LL), 441);
v13073 = t1166;
} else {
int32_t t1167 = v13184;
bool t1168 = t1167 == ((int32_t)3LL);
if (t1168) {
int32_t t1169 = v13111;
bool t1170 = t1169 > ((int32_t)0LL);
bool t1171 = t1170;
if (t1171) {
int32_t t1172 = v13111;
int32_t t1173 = sub_i32(t1172, ((int32_t)3LL), 443);
int32_t t1174 = checked_index(t1173, v12881.len, 443);
int32_t t1175 = ((int32_t *)v12881.data)[t1174];
int32_t t1176 = v13073;
bool t1177 = t1175 == t1176;
t1171 = t1177; }
if (t1171) {
int32_t t1178 = checked_index(((int32_t)0LL), v12861.len, 444);
int32_t t1179 = v13146;
((int32_t *)v12861.data)[t1178] = t1179;
return ((int32_t)4LL);
} else {
}
int32_t t1180 = v13073;
bool t1181 = t1180 > ((int32_t)0LL);
if (t1181) {
int32_t t1182 = v13073;
int32_t t1183 = sub_i32(t1182, ((int32_t)1LL), 447);
v13073 = t1183;
} else {
}
} else {
}
}
}
}
int32_t t1184 = v13146;
int32_t t1185 = v13256;
((int32_t *)v12861.data)[t1184] = t1185;
int32_t t1186 = v13184;
v13127 = t1186;
}
return ((int32_t)0LL);
}
int32_t bfcore_assemble(Array v14962, Array v14977, int32_t v14993, Array v15004) {
int32_t v15038 = ((int32_t)0LL);
int32_t t1187 = v14977.len;
int32_t t1188 = t1187;
for (int32_t v15052 = ((int32_t)0LL); v15052 < t1188; ++v15052) {
int32_t t1189 = v15052;
int32_t t1190 = ((int32_t *)v14977.data)[t1189];
int32_t v15090 = t1190;
int32_t t1191 = v14993;
int32_t v15120 = t1191;
int32_t t1192 = v14993;
int32_t v15143 = t1192;
int32_t t1193 = v15052;
int32_t t1194 = mul_i32(t1193, ((int32_t)2LL), 460);
int32_t t1195 = v14962.len;
bool t1196 = t1194 < t1195;
if (t1196) {
int32_t t1197 = v15052;
int32_t t1198 = mul_i32(((int32_t)2LL), t1197, 461);
int32_t t1199 = checked_index(t1198, v14962.len, 461);
int32_t t1200 = ((int32_t *)v14962.data)[t1199];
v15120 = t1200;
int32_t t1201 = v15052;
int32_t t1202 = mul_i32(((int32_t)2LL), t1201, 462);
int32_t t1203 = add_i32(t1202, ((int32_t)1LL), 462);
int32_t t1204 = checked_index(t1203, v14962.len, 462);
int32_t t1205 = ((int32_t *)v14962.data)[t1204];
v15143 = t1205;
} else {
}
int32_t t1206 = v15090;
bool t1207 = t1206 < ((int32_t)0LL);
if (t1207) {
int32_t t1208 = v15038;
int32_t t1209 = sub_i32(t1208, ((int32_t)1LL), 464);
int32_t t1210 = checked_index(t1209, v15004.len, 464);
((int32_t *)v15004.data)[t1210] = ((int32_t)-1LL);
} else {
int32_t t1211 = v15090;
int32_t t1212 = rem_i32(t1211, ((int32_t)2LL), 466);
bool t1213 = t1212 == ((int32_t)1LL);
if (t1213) {
int32_t t1214 = v15038;
int32_t t1215 = checked_index(t1214, v15004.len, 467);
int32_t t1216 = v15052;
int32_t t1217 = mul_i32(t1216, ((int32_t)2LL), 467);
int32_t t1218 = sub_i32(t1217, ((int32_t)1LL), 467);
int32_t t1219 = checked_index(t1218, v14962.len, 467);
int32_t t1220 = ((int32_t *)v14962.data)[t1219];
((int32_t *)v15004.data)[t1215] = t1220;
int32_t t1221 = v15038;
int32_t t1222 = add_i32(t1221, ((int32_t)1LL), 468);
int32_t t1223 = checked_index(t1222, v15004.len, 468);
((int32_t *)v15004.data)[t1223] = ((int32_t)-2LL);
int32_t t1224 = v15038;
int32_t t1225 = add_i32(t1224, ((int32_t)2LL), 469);
v15038 = t1225;
} else {
}
int32_t t1226 = v15090;
int32_t t1227 = div_i32(t1226, ((int32_t)2LL), 470);
int32_t v15473 = t1227;
for (;;) {
int32_t t1228 = v15473;
bool t1229 = t1228 > ((int32_t)0LL);
if (!(t1229)) break;
int32_t t1230 = v15038;
int32_t t1231 = checked_index(t1230, v15004.len, 472);
int32_t t1232 = v15120;
((int32_t *)v15004.data)[t1231] = t1232;
int32_t t1233 = v15038;
int32_t t1234 = add_i32(t1233, ((int32_t)1LL), 473);
int32_t t1235 = checked_index(t1234, v15004.len, 473);
((int32_t *)v15004.data)[t1235] = ((int32_t)-3LL);
int32_t t1236 = v15038;
int32_t t1237 = add_i32(t1236, ((int32_t)2LL), 474);
v15038 = t1237;
int32_t t1238 = v15473;
int32_t t1239 = sub_i32(t1238, ((int32_t)1LL), 475);
v15473 = t1239;
}
}
int32_t t1240 = v15038;
int32_t t1241 = checked_index(t1240, v15004.len, 476);
int32_t t1242 = v15120;
((int32_t *)v15004.data)[t1241] = t1242;
int32_t t1243 = v15038;
int32_t t1244 = add_i32(t1243, ((int32_t)1LL), 477);
int32_t t1245 = checked_index(t1244, v15004.len, 477);
int32_t t1246 = v15143;
((int32_t *)v15004.data)[t1245] = t1246;
int32_t t1247 = v15038;
int32_t t1248 = add_i32(t1247, ((int32_t)2LL), 478);
v15038 = t1248;
}
int32_t t1249 = v15038;
return t1249;
}
int32_t bfcore_type_order(Array v16011, Array v16030, Array v16045) {
int32_t t1250 = v16045.len;
int32_t v16078 = t1250;
int32_t v16106 = ((int32_t)0LL);
int32_t t1251 = v16078;
int32_t t1252 = t1251;
for (int32_t v16123 = ((int32_t)0LL); v16123 < t1252; ++v16123) {
int32_t t1253 = v16123;
int32_t t1254 = mul_i32(t1253, ((int32_t)4LL), 489);
int32_t v16146 = t1254;
int32_t t1255 = v16146;
int32_t t1256 = checked_index(t1255, v16011.len, 490);
int32_t t1257 = ((int32_t *)v16011.data)[t1256];
bool t1258 = t1257 > ((int32_t)65536LL);
if (t1258) {
int32_t t1259 = checked_index(((int32_t)0LL), v16045.len, 491);
int32_t t1260 = v16123;
((int32_t *)v16045.data)[t1259] = t1260;
return ((int32_t)-1LL);
} else {
}
int32_t t1261 = v16146;
int32_t t1262 = add_i32(t1261, ((int32_t)1LL), 493);
int32_t t1263 = checked_index(t1262, v16011.len, 493);
int32_t t1264 = ((int32_t *)v16011.data)[t1263];
bool t1265 = t1264 == ((int32_t)0LL);
if (t1265) {
int32_t t1266 = v16106;
int32_t t1267 = checked_index(t1266, v16045.len, 494);
int32_t t1268 = v16123;
((int32_t *)v16045.data)[t1267] = t1268;
int32_t t1269 = v16106;
int32_t t1270 = add_i32(t1269, ((int32_t)1LL), 495);
v16106 = t1270;
} else {
}
}
int32_t v16317 = ((int32_t)0LL);
for (;;) {
int32_t t1271 = v16317;
int32_t t1272 = v16106;
bool t1273 = t1271 < t1272;
if (!(t1273)) break;
int32_t t1274 = v16317;
int32_t t1275 = checked_index(t1274, v16045.len, 498);
int32_t t1276 = ((int32_t *)v16045.data)[t1275];
int32_t t1277 = mul_i32(t1276, ((int32_t)4LL), 498);
int32_t v16361 = t1277;
int32_t t1278 = v16317;
int32_t t1279 = add_i32(t1278, ((int32_t)1LL), 499);
v16317 = t1279;
int32_t t1280 = v16361;
int32_t t1281 = add_i32(t1280, ((int32_t)2LL), 500);
int32_t t1282 = checked_index(t1281, v16011.len, 500);
int32_t t1283 = ((int32_t *)v16011.data)[t1282];
int32_t v16411 = t1283;
for (;;) {
int32_t t1284 = v16411;
bool t1285 = t1284 >= ((int32_t)0LL);
if (!(t1285)) break;
int32_t t1286 = v16411;
int32_t t1287 = checked_index(t1286, v16030.len, 502);
int32_t t1288 = ((int32_t *)v16030.data)[t1287];
int32_t v16466 = t1288;
int32_t t1289 = v16466;
int32_t t1290 = mul_i32(t1289, ((int32_t)4LL), 503);
int32_t v16500 = t1290;
int32_t t1291 = v16500;
int32_t t1292 = checked_index(t1291, v16011.len, 504);
int32_t t1293 = ((int32_t *)v16011.data)[t1292];
int32_t t1294 = v16361;
int32_t t1295 = checked_index(t1294, v16011.len, 504);
int32_t t1296 = ((int32_t *)v16011.data)[t1295];
int32_t t1297 = sub_i32(((int32_t)65536LL), t1296, 504);
bool t1298 = t1293 > t1297;
if (t1298) {
int32_t t1299 = checked_index(((int32_t)0LL), v16045.len, 505);
int32_t t1300 = v16466;
((int32_t *)v16045.data)[t1299] = t1300;
return ((int32_t)-1LL);
} else {
}
int32_t t1301 = v16500;
int32_t t1302 = checked_index(t1301, v16011.len, 507);
int32_t t1303 = ((int32_t *)v16011.data)[t1302];
int32_t t1304 = v16361;
int32_t t1305 = checked_index(t1304, v16011.len, 507);
int32_t t1306 = ((int32_t *)v16011.data)[t1305];
((int32_t *)v16011.data)[t1302] = add_i32(t1303, t1306, 507);
int32_t t1307 = v16500;
int32_t t1308 = add_i32(t1307, ((int32_t)3LL), 508);
int32_t t1309 = checked_index(t1308, v16011.len, 508);
int32_t t1310 = ((int32_t *)v16011.data)[t1309];
int32_t t1311 = v16361;
int32_t t1312 = add_i32(t1311, ((int32_t)3LL), 508);
int32_t t1313 = checked_index(t1312, v16011.len, 508);
int32_t t1314 = ((int32_t *)v16011.data)[t1313];
bool t1315 = t1310 <= t1314;
if (t1315) {
int32_t t1316 = v16500;
int32_t t1317 = add_i32(t1316, ((int32_t)3LL), 509);
int32_t t1318 = checked_index(t1317, v16011.len, 509);
int32_t t1319 = v16361;
int32_t t1320 = add_i32(t1319, ((int32_t)3LL), 509);
int32_t t1321 = checked_index(t1320, v16011.len, 509);
int32_t t1322 = ((int32_t *)v16011.data)[t1321];
int32_t t1323 = add_i32(t1322, ((int32_t)1LL), 509);
((int32_t *)v16011.data)[t1318] = t1323;
} else {
}
int32_t t1324 = v16500;
int32_t t1325 = add_i32(t1324, ((int32_t)3LL), 510);
int32_t t1326 = checked_index(t1325, v16011.len, 510);
int32_t t1327 = ((int32_t *)v16011.data)[t1326];
bool t1328 = t1327 > ((int32_t)64LL);
if (t1328) {
int32_t t1329 = checked_index(((int32_t)0LL), v16045.len, 511);
int32_t t1330 = v16466;
((int32_t *)v16045.data)[t1329] = t1330;
return ((int32_t)-3LL);
} else {
}
int32_t t1331 = v16500;
int32_t t1332 = add_i32(t1331, ((int32_t)1LL), 513);
int32_t t1333 = checked_index(t1332, v16011.len, 513);
int32_t t1334 = ((int32_t *)v16011.data)[t1333];
((int32_t *)v16011.data)[t1333] = sub_i32(t1334, ((int32_t)1LL), 513);
int32_t t1335 = v16500;
int32_t t1336 = add_i32(t1335, ((int32_t)1LL), 514);
int32_t t1337 = checked_index(t1336, v16011.len, 514);
int32_t t1338 = ((int32_t *)v16011.data)[t1337];
bool t1339 = t1338 == ((int32_t)0LL);
if (t1339) {
int32_t t1340 = v16106;
int32_t t1341 = checked_index(t1340, v16045.len, 515);
int32_t t1342 = v16466;
((int32_t *)v16045.data)[t1341] = t1342;
int32_t t1343 = v16106;
int32_t t1344 = add_i32(t1343, ((int32_t)1LL), 516);
v16106 = t1344;
} else {
}
int32_t t1345 = v16411;
int32_t t1346 = add_i32(t1345, ((int32_t)1LL), 517);
int32_t t1347 = checked_index(t1346, v16030.len, 517);
int32_t t1348 = ((int32_t *)v16030.data)[t1347];
v16411 = t1348;
}
}
int32_t t1349 = v16106;
int32_t t1350 = v16078;
bool t1351 = t1349 < t1350;
if (t1351) {
int32_t t1352 = v16078;
int32_t t1353 = t1352;
for (int32_t v17018 = ((int32_t)0LL); v17018 < t1353; ++v17018) {
int32_t t1354 = v17018;
int32_t t1355 = mul_i32(t1354, ((int32_t)4LL), 520);
int32_t t1356 = add_i32(t1355, ((int32_t)1LL), 520);
int32_t t1357 = checked_index(t1356, v16011.len, 520);
int32_t t1358 = ((int32_t *)v16011.data)[t1357];
bool t1359 = t1358 > ((int32_t)0LL);
if (t1359) {
int32_t t1360 = checked_index(((int32_t)0LL), v16045.len, 521);
int32_t t1361 = v17018;
((int32_t *)v16045.data)[t1360] = t1361;
return ((int32_t)-2LL);
} else {
}
}
} else {
}
return ((int32_t)0LL);
}
int32_t bfcore_declaration(Array v17405, int32_t v17421, Array v17432) {
int32_t v17464 = ((int32_t)4LL);
int32_t v17481 = ((int32_t)5LL);
int32_t t1362 = v17421;
bool t1363 = t1362 != ((int32_t)0LL);
if (t1363) {
v17464 = ((int32_t)6LL);
v17481 = ((int32_t)7LL);
} else {
}
int32_t t1364 = checked_index(((int32_t)0LL), v17432.len, 535);
((int32_t *)v17432.data)[t1364] = ((int32_t)0LL);
int32_t t1365 = checked_index(((int32_t)1LL), v17432.len, 536);
((int32_t *)v17432.data)[t1365] = ((int32_t)-1LL);
int32_t t1366 = checked_index(((int32_t)0LL), v17405.len, 537);
int32_t t1367 = ((int32_t *)v17405.data)[t1366];
bool t1368 = t1367 != ((int32_t)1LL);
bool t1369 = t1368;
if (t1369) {
int32_t t1370 = checked_index(((int32_t)0LL), v17405.len, 537);
int32_t t1371 = ((int32_t *)v17405.data)[t1370];
bool t1372 = t1371 != ((int32_t)2LL);
t1369 = t1372; }
if (t1369) {
return ((int32_t)-1LL);
} else {
}
int32_t t1373 = checked_index(((int32_t)0LL), v17432.len, 539);
((int32_t *)v17432.data)[t1373] = ((int32_t)1LL);
int32_t t1374 = checked_index(((int32_t)1LL), v17405.len, 540);
int32_t t1375 = ((int32_t *)v17405.data)[t1374];
int32_t t1376 = v17464;
bool t1377 = t1375 != t1376;
if (t1377) {
int32_t t1378 = v17464;
int32_t t1379 = sub_i32(0, t1378, 541);
return t1379;
} else {
}
int32_t v17701 = ((int32_t)2LL);
int32_t v17715 = ((int32_t)2LL);
for (;;) {
int32_t t1380 = v17701;
int32_t t1381 = checked_index(t1380, v17405.len, 544);
int32_t t1382 = ((int32_t *)v17405.data)[t1381];
int32_t t1383 = v17481;
bool t1384 = t1382 != t1383;
if (!(t1384)) break;
int32_t t1385 = checked_index(((int32_t)0LL), v17432.len, 545);
int32_t t1386 = v17701;
((int32_t *)v17432.data)[t1385] = t1386;
int32_t t1387 = v17701;
int32_t t1388 = checked_index(t1387, v17405.len, 546);
int32_t t1389 = ((int32_t *)v17405.data)[t1388];
bool t1390 = t1389 != ((int32_t)1LL);
bool t1391 = t1390;
if (t1391) {
int32_t t1392 = v17701;
int32_t t1393 = checked_index(t1392, v17405.len, 546);
int32_t t1394 = ((int32_t *)v17405.data)[t1393];
bool t1395 = t1394 != ((int32_t)2LL);
t1391 = t1395; }
if (t1391) {
return ((int32_t)-1LL);
} else {
}
int32_t t1396 = v17715;
int32_t t1397 = checked_index(t1396, v17432.len, 548);
int32_t t1398 = v17701;
((int32_t *)v17432.data)[t1397] = t1398;
int32_t t1399 = v17701;
int32_t t1400 = add_i32(t1399, ((int32_t)1LL), 549);
v17701 = t1400;
int32_t t1401 = v17715;
int32_t t1402 = add_i32(t1401, ((int32_t)1LL), 550);
int32_t t1403 = checked_index(t1402, v17432.len, 550);
((int32_t *)v17432.data)[t1403] = ((int32_t)-1LL);
int32_t t1404 = v17715;
int32_t t1405 = add_i32(t1404, ((int32_t)2LL), 551);
int32_t t1406 = checked_index(t1405, v17432.len, 551);
((int32_t *)v17432.data)[t1406] = ((int32_t)-1LL);
int32_t t1407 = v17421;
bool t1408 = t1407 != ((int32_t)2LL);
bool t1409 = t1408;
if (!t1409) {
int32_t t1410 = v17701;
int32_t t1411 = checked_index(t1410, v17405.len, 552);
int32_t t1412 = ((int32_t *)v17405.data)[t1411];
bool t1413 = t1412 == ((int32_t)4LL);
t1409 = t1413; }
if (t1409) {
int32_t t1414 = checked_index(((int32_t)0LL), v17432.len, 553);
int32_t t1415 = v17701;
((int32_t *)v17432.data)[t1414] = t1415;
int32_t t1416 = v17421;
bool t1417 = t1416 != ((int32_t)2LL);
bool t1418 = t1417;
if (t1418) {
int32_t t1419 = v17701;
int32_t t1420 = checked_index(t1419, v17405.len, 554);
int32_t t1421 = ((int32_t *)v17405.data)[t1420];
bool t1422 = t1421 != ((int32_t)8LL);
t1418 = t1422; }
if (t1418) {
return ((int32_t)-8LL);
} else {
}
int32_t t1423 = v17701;
int32_t t1424 = add_i32(t1423, ((int32_t)1LL), 556);
v17701 = t1424;
int32_t t1425 = v17715;
int32_t t1426 = add_i32(t1425, ((int32_t)1LL), 557);
int32_t t1427 = checked_index(t1426, v17432.len, 557);
int32_t t1428 = v17701;
((int32_t *)v17432.data)[t1427] = t1428;
int32_t t1429 = v17421;
bool t1430 = t1429 == ((int32_t)0LL);
bool t1431 = t1430;
if (t1431) {
int32_t t1432 = v17701;
int32_t t1433 = checked_index(t1432, v17405.len, 558);
int32_t t1434 = ((int32_t *)v17405.data)[t1433];
bool t1435 = t1434 == ((int32_t)11LL);
t1431 = t1435; }
if (t1431) {
int32_t t1436 = v17701;
int32_t t1437 = add_i32(t1436, ((int32_t)1LL), 559);
v17701 = t1437;
int32_t t1438 = v17701;
int32_t t1439 = checked_index(t1438, v17405.len, 560);
int32_t t1440 = ((int32_t *)v17405.data)[t1439];
bool t1441 = t1440 == ((int32_t)3LL);
if (t1441) {
int32_t t1442 = v17701;
int32_t t1443 = add_i32(t1442, ((int32_t)1LL), 561);
v17701 = t1443;
} else {
}
} else {
}
int32_t t1444 = checked_index(((int32_t)0LL), v17432.len, 562);
int32_t t1445 = v17701;
((int32_t *)v17432.data)[t1444] = t1445;
int32_t t1446 = v17701;
int32_t t1447 = checked_index(t1446, v17405.len, 563);
int32_t t1448 = ((int32_t *)v17405.data)[t1447];
bool t1449 = t1448 != ((int32_t)1LL);
bool t1450 = t1449;
if (t1450) {
int32_t t1451 = v17701;
int32_t t1452 = checked_index(t1451, v17405.len, 563);
int32_t t1453 = ((int32_t *)v17405.data)[t1452];
bool t1454 = t1453 != ((int32_t)2LL);
t1450 = t1454; }
if (t1450) {
return ((int32_t)-1LL);
} else {
}
int32_t t1455 = v17701;
int32_t t1456 = checked_index(t1455, v17405.len, 565);
int32_t t1457 = ((int32_t *)v17405.data)[t1456];
bool t1458 = t1457 == ((int32_t)2LL);
bool v18340 = t1458;
int32_t t1459 = v17701;
int32_t t1460 = add_i32(t1459, ((int32_t)1LL), 566);
v17701 = t1460;
int32_t t1461 = v17421;
bool t1462 = t1461 == ((int32_t)0LL);
bool t1463 = t1462;
if (t1463) {
bool t1464 = v18340;
t1463 = t1464; }
bool t1465 = t1463;
if (t1465) {
int32_t t1466 = v17701;
int32_t t1467 = checked_index(t1466, v17405.len, 567);
int32_t t1468 = ((int32_t *)v17405.data)[t1467];
bool t1469 = t1468 == ((int32_t)14LL);
t1465 = t1469; }
if (t1465) {
int32_t t1470 = v17701;
int32_t t1471 = add_i32(t1470, ((int32_t)1LL), 568);
v17701 = t1471;
int32_t t1472 = checked_index(((int32_t)0LL), v17432.len, 569);
int32_t t1473 = v17701;
((int32_t *)v17432.data)[t1472] = t1473;
int32_t t1474 = v17701;
int32_t t1475 = checked_index(t1474, v17405.len, 570);
int32_t t1476 = ((int32_t *)v17405.data)[t1475];
bool t1477 = t1476 != ((int32_t)1LL);
bool t1478 = t1477;
if (t1478) {
int32_t t1479 = v17701;
int32_t t1480 = checked_index(t1479, v17405.len, 570);
int32_t t1481 = ((int32_t *)v17405.data)[t1480];
bool t1482 = t1481 != ((int32_t)2LL);
t1478 = t1482; }
if (t1478) {
return ((int32_t)-1LL);
} else {
}
int32_t t1483 = v17701;
int32_t t1484 = add_i32(t1483, ((int32_t)1LL), 572);
v17701 = t1484;
int32_t t1485 = checked_index(((int32_t)0LL), v17432.len, 573);
int32_t t1486 = v17701;
((int32_t *)v17432.data)[t1485] = t1486;
int32_t t1487 = v17701;
int32_t t1488 = checked_index(t1487, v17405.len, 574);
int32_t t1489 = ((int32_t *)v17405.data)[t1488];
bool t1490 = t1489 != ((int32_t)15LL);
if (t1490) {
return ((int32_t)-15LL);
} else {
}
int32_t t1491 = v17701;
int32_t t1492 = add_i32(t1491, ((int32_t)1LL), 576);
v17701 = t1492;
} else {
}
int32_t t1493 = v17421;
bool t1494 = t1493 == ((int32_t)0LL);
bool t1495 = t1494;
if (t1495) {
int32_t t1496 = v17701;
int32_t t1497 = checked_index(t1496, v17405.len, 577);
int32_t t1498 = ((int32_t *)v17405.data)[t1497];
bool t1499 = t1498 == ((int32_t)12LL);
t1495 = t1499; }
if (t1495) {
int32_t t1500 = v17701;
int32_t t1501 = add_i32(t1500, ((int32_t)1LL), 578);
v17701 = t1501;
int32_t t1502 = checked_index(((int32_t)0LL), v17432.len, 579);
int32_t t1503 = v17701;
((int32_t *)v17432.data)[t1502] = t1503;
int32_t t1504 = v17701;
int32_t t1505 = checked_index(t1504, v17405.len, 580);
int32_t t1506 = ((int32_t *)v17405.data)[t1505];
bool t1507 = t1506 != ((int32_t)13LL);
if (t1507) {
return ((int32_t)-13LL);
} else {
}
int32_t t1508 = v17701;
int32_t t1509 = add_i32(t1508, ((int32_t)1LL), 582);
v17701 = t1509;
} else {
}
int32_t t1510 = v17715;
int32_t t1511 = add_i32(t1510, ((int32_t)2LL), 583);
int32_t t1512 = checked_index(t1511, v17432.len, 583);
int32_t t1513 = v17701;
((int32_t *)v17432.data)[t1512] = t1513;
int32_t t1514 = v17421;
bool t1515 = t1514 == ((int32_t)2LL);
if (t1515) {
int32_t t1516 = checked_index(((int32_t)0LL), v17432.len, 585);
int32_t t1517 = v17701;
((int32_t *)v17432.data)[t1516] = t1517;
int32_t t1518 = v17701;
int32_t t1519 = checked_index(t1518, v17405.len, 586);
int32_t t1520 = ((int32_t *)v17405.data)[t1519];
bool t1521 = t1520 != ((int32_t)5LL);
if (t1521) {
return ((int32_t)-5LL);
} else {
}
int32_t t1522 = v17701;
int32_t t1523 = add_i32(t1522, ((int32_t)1LL), 588);
v17701 = t1523;
} else {
}
} else {
}
int32_t t1524 = v17715;
int32_t t1525 = add_i32(t1524, ((int32_t)3LL), 589);
v17715 = t1525;
int32_t t1526 = v17701;
int32_t t1527 = checked_index(t1526, v17405.len, 590);
int32_t t1528 = ((int32_t *)v17405.data)[t1527];
bool t1529 = t1528 != ((int32_t)9LL);
bool t1530 = t1529;
if (t1530) {
int32_t t1531 = v17421;
bool t1532 = t1531 != ((int32_t)0LL);
bool t1533 = t1532;
if (t1533) {
int32_t t1534 = v17701;
int32_t t1535 = checked_index(t1534, v17405.len, 590);
int32_t t1536 = ((int32_t *)v17405.data)[t1535];
bool t1537 = t1536 == ((int32_t)10LL);
t1533 = t1537; }
bool t1538 = !(t1533);
t1530 = t1538; }
if (t1530) {
break;
} else {
}
int32_t t1539 = v17701;
int32_t t1540 = add_i32(t1539, ((int32_t)1LL), 592);
v17701 = t1540;
int32_t t1541 = v17421;
bool t1542 = t1541 != ((int32_t)0LL);
bool t1543 = t1542;
if (t1543) {
int32_t t1544 = v17701;
int32_t t1545 = checked_index(t1544, v17405.len, 593);
int32_t t1546 = ((int32_t *)v17405.data)[t1545];
bool t1547 = t1546 == ((int32_t)10LL);
t1543 = t1547; }
if (t1543) {
int32_t t1548 = v17701;
int32_t t1549 = add_i32(t1548, ((int32_t)1LL), 594);
v17701 = t1549;
} else {
}
}
int32_t t1550 = checked_index(((int32_t)0LL), v17432.len, 595);
int32_t t1551 = v17701;
((int32_t *)v17432.data)[t1550] = t1551;
int32_t t1552 = v17701;
int32_t t1553 = checked_index(t1552, v17405.len, 596);
int32_t t1554 = ((int32_t *)v17405.data)[t1553];
int32_t t1555 = v17481;
bool t1556 = t1554 != t1555;
if (t1556) {
int32_t t1557 = v17481;
int32_t t1558 = sub_i32(0, t1557, 597);
return t1558;
} else {
}
int32_t t1559 = v17701;
int32_t t1560 = add_i32(t1559, ((int32_t)1LL), 598);
v17701 = t1560;
int32_t t1561 = v17421;
bool t1562 = t1561 == ((int32_t)0LL);
bool t1563 = t1562;
if (t1563) {
int32_t t1564 = v17701;
int32_t t1565 = checked_index(t1564, v17405.len, 599);
int32_t t1566 = ((int32_t *)v17405.data)[t1565];
bool t1567 = t1566 == ((int32_t)8LL);
t1563 = t1567; }
if (t1563) {
int32_t t1568 = v17701;
int32_t t1569 = add_i32(t1568, ((int32_t)1LL), 600);
v17701 = t1569;
int32_t t1570 = checked_index(((int32_t)0LL), v17432.len, 601);
int32_t t1571 = v17701;
((int32_t *)v17432.data)[t1570] = t1571;
int32_t t1572 = v17701;
int32_t t1573 = checked_index(t1572, v17405.len, 602);
int32_t t1574 = ((int32_t *)v17405.data)[t1573];
bool t1575 = t1574 != ((int32_t)1LL);
bool t1576 = t1575;
if (t1576) {
int32_t t1577 = v17701;
int32_t t1578 = checked_index(t1577, v17405.len, 602);
int32_t t1579 = ((int32_t *)v17405.data)[t1578];
bool t1580 = t1579 != ((int32_t)2LL);
t1576 = t1580; }
if (t1576) {
return ((int32_t)-1LL);
} else {
}
int32_t t1581 = checked_index(((int32_t)1LL), v17432.len, 604);
int32_t t1582 = v17701;
((int32_t *)v17432.data)[t1581] = t1582;
int32_t t1583 = v17701;
int32_t t1584 = add_i32(t1583, ((int32_t)1LL), 605);
v17701 = t1584;
} else {
}
int32_t t1585 = checked_index(((int32_t)0LL), v17432.len, 606);
int32_t t1586 = v17701;
((int32_t *)v17432.data)[t1585] = t1586;
int32_t t1587 = v17715;
return t1587;
}
int32_t bfcore_api(Array v19630, Array v19640, Array v19655) {
int32_t v19687 = ((int32_t)0LL);
int32_t v19701 = ((int32_t)0LL);
int32_t v19715 = ((int32_t)0LL);
for (;;) {
int32_t t1588 = v19687;
int32_t t1589 = v19640.len;
bool t1590 = t1588 < t1589;
if (!(t1590)) break;
int32_t t1591 = v19687;
int32_t t1592 = checked_index(t1591, v19640.len, 616);
int32_t t1593 = ((int32_t *)v19640.data)[t1592];
int32_t v19769 = t1593;
int32_t t1594 = v19687;
int32_t t1595 = add_i32(t1594, ((int32_t)1LL), 617);
int32_t t1596 = checked_index(t1595, v19640.len, 617);
int32_t t1597 = ((int32_t *)v19640.data)[t1596];
int32_t v19794 = t1597;
int32_t t1598 = v19769;
int32_t t1599 = bf_text_octet(v19630, t1598, 618);
int32_t v19823 = t1599;
int32_t t1600 = v19823;
bool t1601 = t1600 == ((int32_t)123LL);
if (t1601) {
int32_t t1602 = v19715;
int32_t t1603 = add_i32(t1602, ((int32_t)1LL), 620);
v19715 = t1603;
} else {
int32_t t1604 = v19823;
bool t1605 = t1604 == ((int32_t)125LL);
if (t1605) {
int32_t t1606 = v19715;
int32_t t1607 = sub_i32(t1606, ((int32_t)1LL), 622);
v19715 = t1607;
} else {
}
}
int32_t v19946 = ((int32_t)0LL);
int32_t t1608 = v19715;
bool t1609 = t1608 == ((int32_t)0LL);
if (t1609) {
int32_t t1610 = v19823;
bool t1611 = t1610 == ((int32_t)102LL);
bool t1612 = t1611;
if (t1612) {
int32_t t1613 = v19794;
int32_t t1614 = v19769;
int32_t t1615 = add_i32(t1614, ((int32_t)2LL), 625);
bool t1616 = t1613 == t1615;
t1612 = t1616; }
bool t1617 = t1612;
if (t1617) {
int32_t t1618 = v19769;
int32_t t1619 = add_i32(t1618, ((int32_t)1LL), 625);
int32_t t1620 = bf_text_octet(v19630, t1619, 625);
bool t1621 = t1620 == ((int32_t)110LL);
t1617 = t1621; }
if (t1617) {
v19946 = ((int32_t)1LL);
} else {
int32_t t1622 = v19823;
bool t1623 = t1622 == ((int32_t)115LL);
bool t1624 = t1623;
if (t1624) {
int32_t t1625 = v19794;
int32_t t1626 = v19769;
int32_t t1627 = add_i32(t1626, ((int32_t)6LL), 627);
bool t1628 = t1625 == t1627;
t1624 = t1628; }
bool t1629 = t1624;
if (t1629) {
int32_t t1630 = v19769;
int32_t t1631 = add_i32(t1630, ((int32_t)1LL), 627);
int32_t t1632 = bf_text_octet(v19630, t1631, 627);
bool t1633 = t1632 == ((int32_t)116LL);
t1629 = t1633; }
bool t1634 = t1629;
if (t1634) {
int32_t t1635 = v19769;
int32_t t1636 = add_i32(t1635, ((int32_t)2LL), 627);
int32_t t1637 = bf_text_octet(v19630, t1636, 627);
bool t1638 = t1637 == ((int32_t)114LL);
t1634 = t1638; }
bool t1639 = t1634;
if (t1639) {
int32_t t1640 = v19769;
int32_t t1641 = add_i32(t1640, ((int32_t)3LL), 627);
int32_t t1642 = bf_text_octet(v19630, t1641, 627);
bool t1643 = t1642 == ((int32_t)117LL);
t1639 = t1643; }
bool t1644 = t1639;
if (t1644) {
int32_t t1645 = v19769;
int32_t t1646 = add_i32(t1645, ((int32_t)4LL), 627);
int32_t t1647 = bf_text_octet(v19630, t1646, 627);
bool t1648 = t1647 == ((int32_t)99LL);
t1644 = t1648; }
bool t1649 = t1644;
if (t1649) {
int32_t t1650 = v19769;
int32_t t1651 = add_i32(t1650, ((int32_t)5LL), 627);
int32_t t1652 = bf_text_octet(v19630, t1651, 627);
bool t1653 = t1652 == ((int32_t)116LL);
t1649 = t1653; }
if (t1649) {
v19946 = ((int32_t)2LL);
} else {
int32_t t1654 = v19823;
bool t1655 = t1654 == ((int32_t)101LL);
bool t1656 = t1655;
if (t1656) {
int32_t t1657 = v19794;
int32_t t1658 = v19769;
int32_t t1659 = add_i32(t1658, ((int32_t)4LL), 629);
bool t1660 = t1657 == t1659;
t1656 = t1660; }
bool t1661 = t1656;
if (t1661) {
int32_t t1662 = v19769;
int32_t t1663 = add_i32(t1662, ((int32_t)1LL), 629);
int32_t t1664 = bf_text_octet(v19630, t1663, 629);
bool t1665 = t1664 == ((int32_t)110LL);
t1661 = t1665; }
bool t1666 = t1661;
if (t1666) {
int32_t t1667 = v19769;
int32_t t1668 = add_i32(t1667, ((int32_t)2LL), 629);
int32_t t1669 = bf_text_octet(v19630, t1668, 629);
bool t1670 = t1669 == ((int32_t)117LL);
t1666 = t1670; }
bool t1671 = t1666;
if (t1671) {
int32_t t1672 = v19769;
int32_t t1673 = add_i32(t1672, ((int32_t)3LL), 629);
int32_t t1674 = bf_text_octet(v19630, t1673, 629);
bool t1675 = t1674 == ((int32_t)109LL);
t1671 = t1675; }
if (t1671) {
v19946 = ((int32_t)3LL);
} else {
}
}
}
} else {
}
int32_t t1676 = v19946;
bool t1677 = t1676 != ((int32_t)0LL);
if (t1677) {
int32_t t1678 = v19794;
int32_t v20473 = t1678;
int32_t t1679 = v19687;
int32_t t1680 = add_i32(t1679, ((int32_t)2LL), 633);
int32_t v20497 = t1680;
for (;;) {
int32_t t1681 = v20497;
int32_t t1682 = v19640.len;
bool t1683 = t1681 < t1682;
if (!(t1683)) break;
int32_t t1684 = v20497;
int32_t t1685 = checked_index(t1684, v19640.len, 635);
int32_t t1686 = ((int32_t *)v19640.data)[t1685];
int32_t v20566 = t1686;
int32_t t1687 = v20497;
int32_t t1688 = add_i32(t1687, ((int32_t)1LL), 636);
int32_t t1689 = checked_index(t1688, v19640.len, 636);
int32_t t1690 = ((int32_t *)v19640.data)[t1689];
int32_t v20600 = t1690;
int32_t t1691 = v20566;
int32_t t1692 = bf_text_octet(v19630, t1691, 637);
bool t1693 = t1692 == ((int32_t)123LL);
if (t1693) {
break;
} else {
}
int32_t t1694 = v20566;
int32_t t1695 = bf_text_octet(v19630, t1694, 639);
bool t1696 = t1695 == ((int32_t)58LL);
bool t1697 = t1696;
if (t1697) {
int32_t t1698 = v20600;
int32_t t1699 = v20566;
int32_t t1700 = add_i32(t1699, ((int32_t)1LL), 639);
bool t1701 = t1698 == t1700;
t1697 = t1701; }
if (t1697) {
int32_t t1702 = v20600;
int32_t v20767 = t1702;
for (;;) {
int32_t t1703 = v20767;
int32_t t1704 = bf_text_length(v19630, 641);
bool t1705 = t1703 < t1704;
bool t1706 = t1705;
if (t1706) {
int32_t t1707 = v20767;
int32_t t1708 = bf_text_octet(v19630, t1707, 641);
bool t1709 = t1708 == ((int32_t)32LL);
bool t1710 = t1709;
if (!t1710) {
int32_t t1711 = v20767;
int32_t t1712 = bf_text_octet(v19630, t1711, 641);
bool t1713 = t1712 == ((int32_t)9LL);
t1710 = t1713; }
t1706 = t1710; }
if (!(t1706)) break;
int32_t t1714 = v20767;
int32_t t1715 = add_i32(t1714, ((int32_t)1LL), 642);
v20767 = t1715;
}
int32_t t1716 = v20767;
int32_t t1717 = bf_text_length(v19630, 643);
bool t1718 = t1716 == t1717;
bool t1719 = t1718;
if (!t1719) {
int32_t t1720 = v20767;
int32_t t1721 = bf_text_octet(v19630, t1720, 643);
bool t1722 = t1721 == ((int32_t)10LL);
t1719 = t1722; }
bool t1723 = t1719;
if (!t1723) {
int32_t t1724 = v20767;
int32_t t1725 = bf_text_octet(v19630, t1724, 643);
bool t1726 = t1725 == ((int32_t)13LL);
t1723 = t1726; }
bool t1727 = t1723;
if (!t1727) {
int32_t t1728 = v20767;
int32_t t1729 = bf_text_octet(v19630, t1728, 643);
bool t1730 = t1729 == ((int32_t)47LL);
t1727 = t1730; }
if (t1727) {
break;
} else {
}
} else {
}
int32_t t1731 = v20600;
v20473 = t1731;
int32_t t1732 = v20497;
int32_t t1733 = add_i32(t1732, ((int32_t)2LL), 646);
v20497 = t1733;
}
int32_t t1734 = v19701;
int32_t t1735 = checked_index(t1734, v19655.len, 647);
int32_t t1736 = v19946;
((int32_t *)v19655.data)[t1735] = t1736;
int32_t t1737 = v19701;
int32_t t1738 = add_i32(t1737, ((int32_t)1LL), 648);
int32_t t1739 = checked_index(t1738, v19655.len, 648);
int32_t t1740 = v19769;
((int32_t *)v19655.data)[t1739] = t1740;
int32_t t1741 = v19701;
int32_t t1742 = add_i32(t1741, ((int32_t)2LL), 649);
int32_t t1743 = checked_index(t1742, v19655.len, 649);
int32_t t1744 = v20473;
((int32_t *)v19655.data)[t1743] = t1744;
int32_t t1745 = v19701;
int32_t t1746 = add_i32(t1745, ((int32_t)3LL), 650);
v19701 = t1746;
} else {
}
int32_t t1747 = v19687;
int32_t t1748 = add_i32(t1747, ((int32_t)2LL), 651);
v19687 = t1748;
}
int32_t t1749 = v19701;
return t1749;
}
