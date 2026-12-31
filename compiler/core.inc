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
int32_t bfcore_overlap(Array v9565, int32_t v9576, Array v9588, int32_t v9599);
int32_t bfcore_loan_block(Array v10315, Array v10331, Array v10346, Array v10365);
int32_t bfcore_loan(Array v11702, Array v11715, Array v11728, int32_t v11748, int32_t v11760, int32_t v11772, Array v11788, Array v11803);
int32_t bfcore_binary_rule(const char * v13161, int32_t v13170);
int32_t bfcore_postfix(Array v13723, Array v13739);
int32_t bfcore_layout(Array v14430, Array v14446, Array v14466);
int32_t bfcore_assemble(Array v16547, Array v16562, int32_t v16578, Array v16589);
int32_t bfcore_type_order(Array v17596, Array v17615, Array v17630);
int32_t bfcore_declaration(Array v18990, int32_t v19006, Array v19017);
int32_t bfcore_api(Array v21215, Array v21225, Array v21240);
int32_t bfcore_binding(Array v23191, int32_t v23207, Array v23223);
int32_t bfcore_body_step(int32_t v24839, int32_t v24847, int32_t v24855, Array v24863);
int32_t bfcore_match_head(Array v27059, int32_t v27070, Array v27082);
int32_t bfcore_cycles(Array v27756, Array v27772, Array v27786, Array v27804);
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
int32_t bfcore_overlap(Array v9565, int32_t v9576, Array v9588, int32_t v9599) {
int32_t t787 = v9576;
int32_t t788 = checked_index(t787, v9565.len, 296);
int32_t t789 = ((int32_t *)v9565.data)[t788];
int32_t v9626 = t789;
int32_t t790 = v9599;
int32_t t791 = checked_index(t790, v9588.len, 297);
int32_t t792 = ((int32_t *)v9588.data)[t791];
int32_t v9647 = t792;
int32_t t793 = v9626;
bool t794 = t793 == ((int32_t)0LL);
bool t795 = t794;
if (!t795) {
int32_t t796 = v9647;
bool t797 = t796 == ((int32_t)0LL);
t795 = t797; }
if (t795) {
return ((int32_t)1LL);
} else {
}
int32_t t798 = v9626;
bool t799 = t798 == ((int32_t)-1LL);
bool t800 = t799;
if (t800) {
int32_t t801 = v9647;
bool t802 = t801 == ((int32_t)-1LL);
t800 = t802; }
if (t800) {
int32_t t803 = v9576;
int32_t t804 = add_i32(t803, ((int32_t)1LL), 301);
int32_t t805 = checked_index(t804, v9565.len, 301);
int32_t t806 = ((int32_t *)v9565.data)[t805];
int32_t t807 = v9576;
int32_t t808 = add_i32(t807, ((int32_t)2LL), 301);
int32_t t809 = checked_index(t808, v9565.len, 301);
int32_t t810 = ((int32_t *)v9565.data)[t809];
bool t811 = t806 == t810;
bool t812 = t811;
if (!t812) {
int32_t t813 = v9599;
int32_t t814 = add_i32(t813, ((int32_t)1LL), 301);
int32_t t815 = checked_index(t814, v9588.len, 301);
int32_t t816 = ((int32_t *)v9588.data)[t815];
int32_t t817 = v9599;
int32_t t818 = add_i32(t817, ((int32_t)2LL), 301);
int32_t t819 = checked_index(t818, v9588.len, 301);
int32_t t820 = ((int32_t *)v9588.data)[t819];
bool t821 = t816 == t820;
t812 = t821; }
if (t812) {
return ((int32_t)0LL);
} else {
}
int32_t t822 = v9576;
int32_t t823 = add_i32(t822, ((int32_t)2LL), 303);
int32_t t824 = checked_index(t823, v9565.len, 303);
int32_t t825 = ((int32_t *)v9565.data)[t824];
int32_t t826 = v9599;
int32_t t827 = add_i32(t826, ((int32_t)1LL), 303);
int32_t t828 = checked_index(t827, v9588.len, 303);
int32_t t829 = ((int32_t *)v9588.data)[t828];
bool t830 = t825 <= t829;
bool t831 = t830;
if (!t831) {
int32_t t832 = v9599;
int32_t t833 = add_i32(t832, ((int32_t)2LL), 303);
int32_t t834 = checked_index(t833, v9588.len, 303);
int32_t t835 = ((int32_t *)v9588.data)[t834];
int32_t t836 = v9576;
int32_t t837 = add_i32(t836, ((int32_t)1LL), 303);
int32_t t838 = checked_index(t837, v9565.len, 303);
int32_t t839 = ((int32_t *)v9565.data)[t838];
bool t840 = t835 <= t839;
t831 = t840; }
if (t831) {
return ((int32_t)0LL);
} else {
}
return ((int32_t)1LL);
} else {
}
int32_t t841 = v9626;
bool t842 = t841 < ((int32_t)0LL);
bool t843 = t842;
if (!t843) {
int32_t t844 = v9647;
bool t845 = t844 < ((int32_t)0LL);
t843 = t845; }
if (t843) {
return ((int32_t)1LL);
} else {
}
int32_t v9972 = ((int32_t)1LL);
for (;;) {
int32_t t846 = v9972;
int32_t t847 = v9626;
bool t848 = t846 <= t847;
bool t849 = t848;
if (t849) {
int32_t t850 = v9972;
int32_t t851 = v9647;
bool t852 = t850 <= t851;
t849 = t852; }
if (!(t849)) break;
int32_t t853 = v9576;
int32_t t854 = v9972;
int32_t t855 = add_i32(t853, t854, 310);
int32_t t856 = checked_index(t855, v9565.len, 310);
int32_t t857 = ((int32_t *)v9565.data)[t856];
int32_t t858 = v9599;
int32_t t859 = v9972;
int32_t t860 = add_i32(t858, t859, 310);
int32_t t861 = checked_index(t860, v9588.len, 310);
int32_t t862 = ((int32_t *)v9588.data)[t861];
bool t863 = t857 != t862;
if (t863) {
return ((int32_t)0LL);
} else {
}
int32_t t864 = v9972;
int32_t t865 = add_i32(t864, ((int32_t)1LL), 312);
v9972 = t865;
}
return ((int32_t)1LL);
}
int32_t bfcore_loan_block(Array v10315, Array v10331, Array v10346, Array v10365) {
int32_t t866 = v10315.len;
int32_t v10396 = t866;
for (;;) {
int32_t t867 = v10396;
bool t868 = t867 > ((int32_t)0LL);
if (!(t868)) break;
int32_t t869 = v10396;
int32_t t870 = sub_i32(t869, ((int32_t)4LL), 321);
v10396 = t870;
int32_t t871 = v10396;
int32_t t872 = add_i32(t871, ((int32_t)1LL), 322);
int32_t t873 = checked_index(t872, v10315.len, 322);
int32_t t874 = ((int32_t *)v10315.data)[t873];
int32_t v10461 = t874;
int32_t t875 = v10461;
int32_t t876 = add_i32(t875, ((int32_t)3LL), 323);
int32_t t877 = checked_index(t876, v10346.len, 323);
int32_t t878 = ((int32_t *)v10346.data)[t877];
int32_t v10492 = t878;
int32_t t879 = v10461;
int32_t t880 = add_i32(t879, ((int32_t)1LL), 324);
int32_t t881 = checked_index(t880, v10346.len, 324);
int32_t t882 = ((int32_t *)v10346.data)[t881];
int32_t v10525 = t882;
int32_t t883 = v10396;
int32_t t884 = checked_index(t883, v10315.len, 325);
int32_t t885 = ((int32_t *)v10315.data)[t884];
bool t886 = t885 == ((int32_t)5LL);
if (t886) {
int32_t t887 = v10525;
bool t888 = t887 != ((int32_t)-2LL);
if (t888) {
int32_t t889 = v10461;
int32_t t890 = add_i32(t889, ((int32_t)2LL), 327);
int32_t t891 = checked_index(t890, v10346.len, 327);
int32_t t892 = ((int32_t *)v10346.data)[t891];
int32_t v10620 = t892;
int32_t t893 = v10525;
bool t894 = t893 == ((int32_t)-1LL);
if (t894) {
int32_t t895 = v10492;
int32_t t896 = checked_index(t895, v10346.len, 329);
int32_t t897 = v10620;
((int32_t *)v10346.data)[t896] = t897;
} else {
int32_t t898 = v10525;
int32_t t899 = add_i32(t898, ((int32_t)2LL), 331);
int32_t t900 = checked_index(t899, v10346.len, 331);
int32_t t901 = v10620;
((int32_t *)v10346.data)[t900] = t901;
}
int32_t t902 = v10620;
bool t903 = t902 >= ((int32_t)0LL);
if (t903) {
int32_t t904 = v10620;
int32_t t905 = add_i32(t904, ((int32_t)1LL), 333);
int32_t t906 = checked_index(t905, v10346.len, 333);
int32_t t907 = v10525;
((int32_t *)v10346.data)[t906] = t907;
} else {
}
int32_t t908 = v10461;
int32_t t909 = add_i32(t908, ((int32_t)1LL), 334);
int32_t t910 = checked_index(t909, v10346.len, 334);
((int32_t *)v10346.data)[t910] = ((int32_t)-2LL);
} else {
}
continue;
} else {
}
int32_t t911 = v10492;
bool t912 = t911 >= ((int32_t)0LL);
bool t913 = t912;
if (t913) {
int32_t t914 = v10525;
bool t915 = t914 == ((int32_t)-2LL);
t913 = t915; }
if (t913) {
int32_t t916 = v10492;
int32_t t917 = checked_index(t916, v10346.len, 337);
int32_t t918 = ((int32_t *)v10346.data)[t917];
int32_t v10958 = t918;
int32_t t919 = v10461;
int32_t t920 = add_i32(t919, ((int32_t)1LL), 338);
int32_t t921 = checked_index(t920, v10346.len, 338);
((int32_t *)v10346.data)[t921] = ((int32_t)-1LL);
int32_t t922 = v10461;
int32_t t923 = add_i32(t922, ((int32_t)2LL), 339);
int32_t t924 = checked_index(t923, v10346.len, 339);
int32_t t925 = v10958;
((int32_t *)v10346.data)[t924] = t925;
int32_t t926 = v10958;
bool t927 = t926 >= ((int32_t)0LL);
if (t927) {
int32_t t928 = v10958;
int32_t t929 = add_i32(t928, ((int32_t)1LL), 341);
int32_t t930 = checked_index(t929, v10346.len, 341);
int32_t t931 = v10461;
((int32_t *)v10346.data)[t930] = t931;
} else {
}
int32_t t932 = v10492;
int32_t t933 = checked_index(t932, v10346.len, 342);
int32_t t934 = v10461;
((int32_t *)v10346.data)[t933] = t934;
} else {
}
int32_t t935 = v10396;
int32_t t936 = add_i32(t935, ((int32_t)2LL), 343);
int32_t t937 = checked_index(t936, v10315.len, 343);
int32_t t938 = ((int32_t *)v10315.data)[t937];
int32_t v11145 = t938;
int32_t t939 = v11145;
bool t940 = t939 < ((int32_t)0LL);
bool v11177 = t940;
bool t941 = v11177;
if (t941) {
int32_t t942 = v11145;
int32_t t943 = sub_i32(0, t942, 346);
int32_t t944 = sub_i32(t943, ((int32_t)1LL), 346);
v11145 = t944;
} else {
}
int32_t t945 = v10461;
int32_t t946 = checked_index(t945, v10346.len, 347);
int32_t t947 = ((int32_t *)v10346.data)[t946];
int32_t v11250 = t947;
for (;;) {
int32_t t948 = v11250;
bool t949 = t948 >= ((int32_t)0LL);
if (!(t949)) break;
int32_t t950 = v11250;
int32_t t951 = add_i32(t950, ((int32_t)4LL), 349);
int32_t t952 = checked_index(t951, v10346.len, 349);
int32_t t953 = ((int32_t *)v10346.data)[t952];
int32_t v11308 = t953;
int32_t t954 = v11308;
bool t955 = t954 < ((int32_t)0LL);
bool v11347 = t955;
bool t956 = v11347;
if (t956) {
int32_t t957 = v11308;
int32_t t958 = sub_i32(0, t957, 352);
int32_t t959 = sub_i32(t958, ((int32_t)1LL), 352);
v11308 = t959;
} else {
}
bool t960 = v11347;
bool t961 = t960;
if (!t961) {
bool t962 = v11177;
t961 = t962; }
bool t963 = t961;
if (t963) {
int32_t t964 = v11308;
int32_t t965 = v11145;
int32_t t966 = bfcore_overlap(v10331, t964, v10331, t965);
bool t967 = t966 == ((int32_t)1LL);
t963 = t967; }
if (t963) {
int32_t t968 = checked_index(((int32_t)0LL), v10365.len, 354);
int32_t t969 = v11250;
int32_t t970 = add_i32(t969, ((int32_t)5LL), 354);
int32_t t971 = checked_index(t970, v10346.len, 354);
int32_t t972 = ((int32_t *)v10346.data)[t971];
((int32_t *)v10365.data)[t968] = t972;
int32_t t973 = v10396;
int32_t t974 = add_i32(t973, ((int32_t)3LL), 355);
int32_t t975 = checked_index(t974, v10315.len, 355);
int32_t t976 = ((int32_t *)v10315.data)[t975];
return t976;
} else {
}
int32_t t977 = v11250;
int32_t t978 = add_i32(t977, ((int32_t)2LL), 356);
int32_t t979 = checked_index(t978, v10346.len, 356);
int32_t t980 = ((int32_t *)v10346.data)[t979];
v11250 = t980;
}
}
return ((int32_t)-1LL);
}
int32_t bfcore_loan(Array v11702, Array v11715, Array v11728, int32_t v11748, int32_t v11760, int32_t v11772, Array v11788, Array v11803) {
int32_t t981 = v11728.len;
int32_t v11833 = t981;
bool v11862 = true;
for (;;) {
bool t982 = v11862;
if (!(t982)) break;
v11862 = false;
int32_t t983 = v11833;
int32_t t984 = t983;
for (int32_t v11932 = ((int32_t)0LL); v11932 < t984; ++v11932) {
int32_t t985 = v11833;
int32_t t986 = v11932;
int32_t t987 = sub_i32(t985, t986, 366);
int32_t t988 = sub_i32(t987, ((int32_t)1LL), 366);
int32_t v11964 = t988;
int32_t t989 = v11964;
int32_t t990 = checked_index(t989, v11728.len, 367);
int32_t t991 = ((int32_t *)v11728.data)[t990];
bool t992 = t991 == ((int32_t)0LL);
if (t992) {
continue;
} else {
}
int32_t t993 = v11964;
int32_t t994 = mul_i32(t993, ((int32_t)4LL), 369);
int32_t v12051 = t994;
int32_t t995 = v12051;
int32_t t996 = add_i32(t995, ((int32_t)2LL), 370);
int32_t t997 = checked_index(t996, v11702.len, 370);
int32_t t998 = ((int32_t *)v11702.data)[t997];
int32_t v12077 = t998;
int32_t t999 = v12051;
int32_t t1000 = add_i32(t999, ((int32_t)3LL), 371);
int32_t t1001 = checked_index(t1000, v11702.len, 371);
int32_t t1002 = ((int32_t *)v11702.data)[t1001];
int32_t v12108 = t1002;
int32_t t1003 = v12077;
bool t1004 = t1003 >= ((int32_t)0LL);
bool t1005 = t1004;
if (t1005) {
int32_t t1006 = v12077;
int32_t t1007 = checked_index(t1006, v11728.len, 372);
int32_t t1008 = ((int32_t *)v11728.data)[t1007];
bool t1009 = t1008 == ((int32_t)2LL);
t1005 = t1009; }
bool t1010 = t1005;
if (!t1010) {
int32_t t1011 = v12108;
bool t1012 = t1011 >= ((int32_t)0LL);
bool t1013 = t1012;
if (t1013) {
int32_t t1014 = v12108;
int32_t t1015 = checked_index(t1014, v11728.len, 372);
int32_t t1016 = ((int32_t *)v11728.data)[t1015];
bool t1017 = t1016 == ((int32_t)2LL);
t1013 = t1017; }
t1010 = t1013; }
bool v12139 = t1010;
int32_t t1018 = v12051;
int32_t t1019 = add_i32(t1018, ((int32_t)1LL), 373);
int32_t t1020 = checked_index(t1019, v11702.len, 373);
int32_t t1021 = ((int32_t *)v11702.data)[t1020];
int32_t v12221 = t1021;
for (;;) {
int32_t t1022 = v12221;
int32_t t1023 = v12051;
int32_t t1024 = checked_index(t1023, v11702.len, 374);
int32_t t1025 = ((int32_t *)v11702.data)[t1024];
bool t1026 = t1022 > t1025;
if (!(t1026)) break;
int32_t t1027 = v12221;
int32_t t1028 = sub_i32(t1027, ((int32_t)4LL), 375);
v12221 = t1028;
int32_t t1029 = v12221;
int32_t t1030 = checked_index(t1029, v11715.len, 376);
int32_t t1031 = ((int32_t *)v11715.data)[t1030];
int32_t v12309 = t1031;
int32_t t1032 = v12221;
int32_t t1033 = add_i32(t1032, ((int32_t)1LL), 377);
int32_t t1034 = checked_index(t1033, v11715.len, 377);
int32_t t1035 = ((int32_t *)v11715.data)[t1034];
int32_t v12341 = t1035;
int32_t t1036 = v12309;
bool t1037 = t1036 == ((int32_t)5LL);
bool t1038 = t1037;
if (t1038) {
int32_t t1039 = v12341;
int32_t t1040 = v11748;
bool t1041 = t1039 == t1040;
t1038 = t1041; }
if (t1038) {
v12139 = false;
} else {
int32_t t1042 = v12309;
bool t1043 = t1042 == ((int32_t)6LL);
if (t1043) {
int32_t t1044 = v12341;
int32_t t1045 = v11748;
bool t1046 = t1044 == t1045;
if (t1046) {
v12139 = true;
} else {
bool t1047 = v12139;
bool t1048 = t1047;
if (t1048) {
int32_t t1049 = v12341;
int32_t t1050 = v11760;
bool t1051 = t1049 == t1050;
t1048 = t1051; }
if (t1048) {
int32_t t1052 = v12221;
int32_t t1053 = add_i32(t1052, ((int32_t)2LL), 384);
int32_t t1054 = checked_index(t1053, v11715.len, 384);
int32_t t1055 = ((int32_t *)v11715.data)[t1054];
int32_t v12615 = t1055;
int32_t t1056 = v12615;
bool t1057 = t1056 < ((int32_t)0LL);
bool v12660 = t1057;
bool t1058 = v12660;
if (t1058) {
int32_t t1059 = v12615;
int32_t t1060 = sub_i32(0, t1059, 387);
int32_t t1061 = sub_i32(t1060, ((int32_t)1LL), 387);
v12615 = t1061;
} else {
}
int32_t t1062 = v11772;
bool t1063 = t1062 == ((int32_t)1LL);
bool t1064 = t1063;
if (!t1064) {
bool t1065 = v12660;
t1064 = t1065; }
bool t1066 = t1064;
if (t1066) {
int32_t t1067 = v12615;
int32_t t1068 = bfcore_overlap(v11803, ((int32_t)0LL), v11788, t1067);
bool t1069 = t1068 == ((int32_t)1LL);
t1066 = t1069; }
if (t1066) {
int32_t t1070 = v12221;
int32_t t1071 = add_i32(t1070, ((int32_t)3LL), 389);
int32_t t1072 = checked_index(t1071, v11715.len, 389);
int32_t t1073 = ((int32_t *)v11715.data)[t1072];
return t1073;
} else {
}
} else {
}
}
} else {
}
}
}
bool t1074 = v12139;
bool t1075 = t1074;
if (t1075) {
int32_t t1076 = v11964;
int32_t t1077 = checked_index(t1076, v11728.len, 390);
int32_t t1078 = ((int32_t *)v11728.data)[t1077];
bool t1079 = t1078 != ((int32_t)2LL);
t1075 = t1079; }
if (t1075) {
int32_t t1080 = v11964;
int32_t t1081 = checked_index(t1080, v11728.len, 391);
((int32_t *)v11728.data)[t1081] = ((int32_t)2LL);
v11862 = true;
} else {
}
}
}
return ((int32_t)-1LL);
}
int32_t bfcore_binary_rule(const char * v13161, int32_t v13170) {
bool t1082 = strcmp(v13161, "\075\075") == 0;
bool t1083 = t1082;
if (!t1083) {
bool t1084 = strcmp(v13161, "\041\075") == 0;
t1083 = t1084; }
if (t1083) {
int32_t t1085 = v13170;
bool t1086 = t1085 != ((int32_t)5LL);
if (t1086) {
return ((int32_t)1LL);
} else {
}
} else {
bool t1087 = strcmp(v13161, "\046\046") == 0;
bool t1088 = t1087;
if (!t1088) {
bool t1089 = strcmp(v13161, "\174\174") == 0;
t1088 = t1089; }
if (t1088) {
int32_t t1090 = v13170;
bool t1091 = t1090 == ((int32_t)3LL);
if (t1091) {
return ((int32_t)1LL);
} else {
}
} else {
int32_t t1092 = v13170;
bool t1093 = t1092 == ((int32_t)1LL);
bool t1094 = t1093;
if (!t1094) {
int32_t t1095 = v13170;
bool t1096 = t1095 == ((int32_t)2LL);
t1094 = t1096; }
if (t1094) {
bool t1097 = strcmp(v13161, "\074") == 0;
bool t1098 = t1097;
if (!t1098) {
bool t1099 = strcmp(v13161, "\076") == 0;
t1098 = t1099; }
bool t1100 = t1098;
if (!t1100) {
bool t1101 = strcmp(v13161, "\074\075") == 0;
t1100 = t1101; }
bool t1102 = t1100;
if (!t1102) {
bool t1103 = strcmp(v13161, "\076\075") == 0;
t1102 = t1103; }
if (t1102) {
return ((int32_t)1LL);
} else {
}
bool t1104 = strcmp(v13161, "\053") == 0;
bool t1105 = t1104;
if (!t1105) {
bool t1106 = strcmp(v13161, "\055") == 0;
t1105 = t1106; }
bool t1107 = t1105;
if (!t1107) {
bool t1108 = strcmp(v13161, "\052") == 0;
t1107 = t1108; }
bool t1109 = t1107;
if (!t1109) {
bool t1110 = strcmp(v13161, "\057") == 0;
t1109 = t1110; }
bool t1111 = t1109;
if (!t1111) {
bool t1112 = strcmp(v13161, "\045") == 0;
bool t1113 = t1112;
if (t1113) {
int32_t t1114 = v13170;
bool t1115 = t1114 == ((int32_t)1LL);
t1113 = t1115; }
t1111 = t1113; }
if (t1111) {
return ((int32_t)2LL);
} else {
}
} else {
}
}
}
return ((int32_t)0LL);
}
int32_t bfcore_postfix(Array v13723, Array v13739) {
int32_t t1116 = v13723.len;
int32_t v13773 = t1116;
int32_t t1117 = v13739.len;
int32_t v13802 = t1117;
int32_t t1118 = v13802;
int32_t v13835 = t1118;
int32_t v13855 = ((int32_t)0LL);
int32_t t1119 = v13773;
int32_t t1120 = t1119;
bool more13869 = ((int32_t)0LL) <= t1120; for (int32_t v13869=((int32_t)0LL); more13869; more13869=(v13869!=t1120), v13869+=more13869) {
int32_t t1121 = v13855;
int32_t t1122 = checked_index(t1121, v13739.len, 419);
int32_t t1123 = v13869;
((int32_t *)v13739.data)[t1122] = t1123;
int32_t t1124 = v13855;
int32_t t1125 = add_i32(t1124, ((int32_t)1LL), 420);
v13855 = t1125;
for (;;) {
int32_t t1126 = v13835;
int32_t t1127 = v13802;
bool t1128 = t1126 < t1127;
if (!(t1128)) break;
int32_t t1129 = v13835;
int32_t t1130 = checked_index(t1129, v13739.len, 422);
int32_t t1131 = ((int32_t *)v13739.data)[t1130];
int32_t v13961 = t1131;
int32_t t1132 = v13869;
int32_t t1133 = v13773;
bool t1134 = t1132 < t1133;
bool t1135 = t1134;
if (t1135) {
int32_t t1136 = v13961;
int32_t t1137 = checked_index(t1136, v13723.len, 423);
int32_t t1138 = ((int32_t *)v13723.data)[t1137];
int32_t t1139 = v13869;
int32_t t1140 = checked_index(t1139, v13723.len, 423);
int32_t t1141 = ((int32_t *)v13723.data)[t1140];
bool t1142 = t1138 < t1141;
t1135 = t1142; }
if (t1135) {
break;
} else {
}
int32_t t1143 = v13855;
int32_t t1144 = checked_index(t1143, v13739.len, 425);
int32_t t1145 = v13961;
int32_t t1146 = sub_i32(0, t1145, 425);
int32_t t1147 = sub_i32(t1146, ((int32_t)1LL), 425);
((int32_t *)v13739.data)[t1144] = t1147;
int32_t t1148 = v13855;
int32_t t1149 = add_i32(t1148, ((int32_t)1LL), 426);
v13855 = t1149;
int32_t t1150 = v13835;
int32_t t1151 = add_i32(t1150, ((int32_t)1LL), 427);
v13835 = t1151;
}
int32_t t1152 = v13869;
int32_t t1153 = v13773;
bool t1154 = t1152 < t1153;
if (t1154) {
int32_t t1155 = v13835;
int32_t t1156 = sub_i32(t1155, ((int32_t)1LL), 429);
v13835 = t1156;
int32_t t1157 = v13835;
int32_t t1158 = checked_index(t1157, v13739.len, 430);
int32_t t1159 = v13869;
((int32_t *)v13739.data)[t1158] = t1159;
} else {
}
}
int32_t t1160 = v13855;
return t1160;
}
int32_t bfcore_layout(Array v14430, Array v14446, Array v14466) {
int32_t v14501 = ((int32_t)0LL);
int32_t v14519 = ((int32_t)1LL);
int32_t v14539 = ((int32_t)2LL);
int32_t v14558 = ((int32_t)3LL);
int32_t v14578 = ((int32_t)4LL);
int32_t v14602 = ((int32_t)5LL);
int32_t v14621 = ((int32_t)6LL);
int32_t v14639 = ((int32_t)0LL);
int32_t v14658 = ((int32_t)0LL);
int32_t v14677 = ((int32_t)0LL);
int32_t v14696 = ((int32_t)0LL);
int32_t v14712 = ((int32_t)0LL);
int32_t t1161 = v14446.len;
int32_t t1162 = t1161;
for (int32_t v14731 = ((int32_t)0LL); v14731 < t1162; ++v14731) {
int32_t t1163 = v14731;
int32_t t1164 = mul_i32(((int32_t)2LL), t1163, 450);
int32_t t1165 = checked_index(t1164, v14430.len, 450);
int32_t t1166 = ((int32_t *)v14430.data)[t1165];
int32_t v14769 = t1166;
int32_t t1167 = v14731;
int32_t t1168 = mul_i32(((int32_t)2LL), t1167, 451);
int32_t t1169 = add_i32(t1168, ((int32_t)1LL), 451);
int32_t t1170 = checked_index(t1169, v14430.len, 451);
int32_t t1171 = ((int32_t *)v14430.data)[t1170];
int32_t v14802 = t1171;
int32_t v14841 = ((int32_t)0LL);
int32_t t1172 = v14802;
bool t1173 = t1172 >= ((int32_t)0LL);
bool t1174 = t1173;
if (t1174) {
int32_t t1175 = v14639;
bool t1176 = t1175 == ((int32_t)0LL);
t1174 = t1176; }
if (t1174) {
int32_t t1177 = v14712;
bool t1178 = t1177 == ((int32_t)1LL);
if (t1178) {
int32_t t1179 = v14769;
bool t1180 = t1179 == ((int32_t)0LL);
bool t1181 = t1180;
if (!t1181) {
int32_t t1182 = v14802;
int32_t t1183 = v14677;
bool t1184 = t1182 <= t1183;
t1181 = t1184; }
if (t1181) {
int32_t t1185 = checked_index(((int32_t)0LL), v14446.len, 456);
int32_t t1186 = v14731;
((int32_t *)v14446.data)[t1185] = t1186;
return ((int32_t)1LL);
} else {
}
int32_t t1187 = v14696;
int32_t t1188 = checked_index(t1187, v14466.len, 458);
int32_t t1189 = v14658;
((int32_t *)v14466.data)[t1188] = t1189;
int32_t t1190 = v14696;
int32_t t1191 = add_i32(t1190, ((int32_t)1LL), 459);
int32_t t1192 = checked_index(t1191, v14466.len, 459);
int32_t t1193 = v14677;
((int32_t *)v14466.data)[t1192] = t1193;
int32_t t1194 = v14696;
int32_t t1195 = add_i32(t1194, ((int32_t)2LL), 460);
int32_t t1196 = checked_index(t1195, v14466.len, 460);
int32_t t1197 = v14802;
((int32_t *)v14466.data)[t1196] = t1197;
int32_t t1198 = v14696;
int32_t t1199 = add_i32(t1198, ((int32_t)3LL), 461);
v14696 = t1199;
v14841 = ((int32_t)-1LL);
} else {
int32_t t1200 = v14712;
bool t1201 = t1200 != ((int32_t)0LL);
bool t1202 = t1201;
if (t1202) {
int32_t t1203 = v14712;
bool t1204 = t1203 != ((int32_t)2LL);
t1202 = t1204; }
bool t1205 = t1202;
if (t1205) {
int32_t t1206 = v14712;
bool t1207 = t1206 != ((int32_t)3LL);
t1205 = t1207; }
bool t1208 = t1205;
if (t1208) {
int32_t t1209 = v14712;
bool t1210 = t1209 != ((int32_t)4LL);
t1208 = t1210; }
bool t1211 = t1208;
if (t1211) {
int32_t t1212 = v14769;
bool t1213 = t1212 != ((int32_t)2LL);
t1211 = t1213; }
if (t1211) {
v14841 = ((int32_t)1LL);
} else {
}
for (;;) {
int32_t t1214 = v14696;
bool t1215 = t1214 > ((int32_t)0LL);
bool t1216 = t1215;
if (t1216) {
int32_t t1217 = v14696;
int32_t t1218 = sub_i32(t1217, ((int32_t)3LL), 466);
int32_t t1219 = checked_index(t1218, v14466.len, 466);
int32_t t1220 = ((int32_t *)v14466.data)[t1219];
int32_t t1221 = v14658;
bool t1222 = t1220 == t1221;
t1216 = t1222; }
if (!(t1216)) break;
int32_t t1223 = v14769;
bool t1224 = t1223 != ((int32_t)0LL);
bool t1225 = t1224;
if (t1225) {
int32_t t1226 = v14802;
int32_t t1227 = v14696;
int32_t t1228 = sub_i32(t1227, ((int32_t)1LL), 467);
int32_t t1229 = checked_index(t1228, v14466.len, 467);
int32_t t1230 = ((int32_t *)v14466.data)[t1229];
bool t1231 = t1226 >= t1230;
t1225 = t1231; }
if (t1225) {
break;
} else {
}
int32_t t1232 = v14769;
bool t1233 = t1232 != ((int32_t)0LL);
bool t1234 = t1233;
if (t1234) {
int32_t t1235 = v14802;
int32_t t1236 = v14696;
int32_t t1237 = sub_i32(t1236, ((int32_t)2LL), 469);
int32_t t1238 = checked_index(t1237, v14466.len, 469);
int32_t t1239 = ((int32_t *)v14466.data)[t1238];
bool t1240 = t1235 > t1239;
t1234 = t1240; }
if (t1234) {
int32_t t1241 = checked_index(((int32_t)0LL), v14446.len, 470);
int32_t t1242 = v14731;
((int32_t *)v14446.data)[t1241] = t1242;
return ((int32_t)2LL);
} else {
}
int32_t t1243 = v14696;
int32_t t1244 = sub_i32(t1243, ((int32_t)3LL), 472);
v14696 = t1244;
int32_t t1245 = v14841;
int32_t t1246 = add_i32(t1245, ((int32_t)2LL), 473);
v14841 = t1246;
}
int32_t t1247 = v14769;
bool t1248 = t1247 != ((int32_t)0LL);
if (t1248) {
int32_t t1249 = v14696;
bool t1250 = t1249 > ((int32_t)0LL);
bool t1251 = t1250;
if (t1251) {
int32_t t1252 = v14696;
int32_t t1253 = sub_i32(t1252, ((int32_t)3LL), 475);
int32_t t1254 = checked_index(t1253, v14466.len, 475);
int32_t t1255 = ((int32_t *)v14466.data)[t1254];
int32_t t1256 = v14658;
bool t1257 = t1255 == t1256;
t1251 = t1257; }
bool v15748 = t1251;
bool t1258 = v15748;
bool t1259 = t1258;
if (t1259) {
int32_t t1260 = v14696;
int32_t t1261 = sub_i32(t1260, ((int32_t)1LL), 476);
int32_t t1262 = checked_index(t1261, v14466.len, 476);
int32_t t1263 = ((int32_t *)v14466.data)[t1262];
int32_t t1264 = v14802;
bool t1265 = t1263 != t1264;
t1259 = t1265; }
bool t1266 = t1259;
if (!t1266) {
bool t1267 = v15748;
bool t1268 = !(t1267);
bool t1269 = t1268;
if (t1269) {
int32_t t1270 = v14658;
bool t1271 = t1270 == ((int32_t)0LL);
t1269 = t1271; }
bool t1272 = t1269;
if (t1272) {
int32_t t1273 = v14802;
bool t1274 = t1273 != ((int32_t)0LL);
t1272 = t1274; }
t1266 = t1272; }
if (t1266) {
int32_t t1275 = checked_index(((int32_t)0LL), v14446.len, 477);
int32_t t1276 = v14731;
((int32_t *)v14446.data)[t1275] = t1276;
return ((int32_t)3LL);
} else {
}
} else {
}
}
int32_t t1277 = v14802;
v14677 = t1277;
} else {
}
int32_t t1278 = v14769;
bool t1279 = t1278 == ((int32_t)5LL);
if (t1279) {
int32_t t1280 = v14639;
int32_t t1281 = add_i32(t1280, ((int32_t)1LL), 481);
v14639 = t1281;
} else {
int32_t t1282 = v14769;
bool t1283 = t1282 == ((int32_t)6LL);
bool t1284 = t1283;
if (t1284) {
int32_t t1285 = v14639;
bool t1286 = t1285 > ((int32_t)0LL);
t1284 = t1286; }
if (t1284) {
int32_t t1287 = v14639;
int32_t t1288 = sub_i32(t1287, ((int32_t)1LL), 483);
v14639 = t1288;
} else {
int32_t t1289 = v14769;
bool t1290 = t1289 == ((int32_t)2LL);
if (t1290) {
int32_t t1291 = v14658;
int32_t t1292 = add_i32(t1291, ((int32_t)1LL), 485);
v14658 = t1292;
} else {
int32_t t1293 = v14769;
bool t1294 = t1293 == ((int32_t)3LL);
if (t1294) {
int32_t t1295 = v14696;
bool t1296 = t1295 > ((int32_t)0LL);
bool t1297 = t1296;
if (t1297) {
int32_t t1298 = v14696;
int32_t t1299 = sub_i32(t1298, ((int32_t)3LL), 487);
int32_t t1300 = checked_index(t1299, v14466.len, 487);
int32_t t1301 = ((int32_t *)v14466.data)[t1300];
int32_t t1302 = v14658;
bool t1303 = t1301 == t1302;
t1297 = t1303; }
if (t1297) {
int32_t t1304 = checked_index(((int32_t)0LL), v14446.len, 488);
int32_t t1305 = v14731;
((int32_t *)v14446.data)[t1304] = t1305;
return ((int32_t)4LL);
} else {
}
int32_t t1306 = v14658;
bool t1307 = t1306 > ((int32_t)0LL);
if (t1307) {
int32_t t1308 = v14658;
int32_t t1309 = sub_i32(t1308, ((int32_t)1LL), 491);
v14658 = t1309;
} else {
}
} else {
}
}
}
}
int32_t t1310 = v14731;
int32_t t1311 = v14841;
((int32_t *)v14446.data)[t1310] = t1311;
int32_t t1312 = v14769;
v14712 = t1312;
}
return ((int32_t)0LL);
}
int32_t bfcore_assemble(Array v16547, Array v16562, int32_t v16578, Array v16589) {
int32_t v16623 = ((int32_t)0LL);
int32_t t1313 = v16562.len;
int32_t t1314 = t1313;
for (int32_t v16637 = ((int32_t)0LL); v16637 < t1314; ++v16637) {
int32_t t1315 = v16637;
int32_t t1316 = ((int32_t *)v16562.data)[t1315];
int32_t v16675 = t1316;
int32_t t1317 = v16578;
int32_t v16705 = t1317;
int32_t t1318 = v16578;
int32_t v16728 = t1318;
int32_t t1319 = v16637;
int32_t t1320 = mul_i32(t1319, ((int32_t)2LL), 504);
int32_t t1321 = v16547.len;
bool t1322 = t1320 < t1321;
if (t1322) {
int32_t t1323 = v16637;
int32_t t1324 = mul_i32(((int32_t)2LL), t1323, 505);
int32_t t1325 = checked_index(t1324, v16547.len, 505);
int32_t t1326 = ((int32_t *)v16547.data)[t1325];
v16705 = t1326;
int32_t t1327 = v16637;
int32_t t1328 = mul_i32(((int32_t)2LL), t1327, 506);
int32_t t1329 = add_i32(t1328, ((int32_t)1LL), 506);
int32_t t1330 = checked_index(t1329, v16547.len, 506);
int32_t t1331 = ((int32_t *)v16547.data)[t1330];
v16728 = t1331;
} else {
}
int32_t t1332 = v16675;
bool t1333 = t1332 < ((int32_t)0LL);
if (t1333) {
int32_t t1334 = v16623;
int32_t t1335 = sub_i32(t1334, ((int32_t)1LL), 508);
int32_t t1336 = checked_index(t1335, v16589.len, 508);
((int32_t *)v16589.data)[t1336] = ((int32_t)-1LL);
} else {
int32_t t1337 = v16675;
int32_t t1338 = rem_i32(t1337, ((int32_t)2LL), 510);
bool t1339 = t1338 == ((int32_t)1LL);
if (t1339) {
int32_t t1340 = v16623;
int32_t t1341 = checked_index(t1340, v16589.len, 511);
int32_t t1342 = v16637;
int32_t t1343 = mul_i32(t1342, ((int32_t)2LL), 511);
int32_t t1344 = sub_i32(t1343, ((int32_t)1LL), 511);
int32_t t1345 = checked_index(t1344, v16547.len, 511);
int32_t t1346 = ((int32_t *)v16547.data)[t1345];
((int32_t *)v16589.data)[t1341] = t1346;
int32_t t1347 = v16623;
int32_t t1348 = add_i32(t1347, ((int32_t)1LL), 512);
int32_t t1349 = checked_index(t1348, v16589.len, 512);
((int32_t *)v16589.data)[t1349] = ((int32_t)-2LL);
int32_t t1350 = v16623;
int32_t t1351 = add_i32(t1350, ((int32_t)2LL), 513);
v16623 = t1351;
} else {
}
int32_t t1352 = v16675;
int32_t t1353 = div_i32(t1352, ((int32_t)2LL), 514);
int32_t v17058 = t1353;
for (;;) {
int32_t t1354 = v17058;
bool t1355 = t1354 > ((int32_t)0LL);
if (!(t1355)) break;
int32_t t1356 = v16623;
int32_t t1357 = checked_index(t1356, v16589.len, 516);
int32_t t1358 = v16705;
((int32_t *)v16589.data)[t1357] = t1358;
int32_t t1359 = v16623;
int32_t t1360 = add_i32(t1359, ((int32_t)1LL), 517);
int32_t t1361 = checked_index(t1360, v16589.len, 517);
((int32_t *)v16589.data)[t1361] = ((int32_t)-3LL);
int32_t t1362 = v16623;
int32_t t1363 = add_i32(t1362, ((int32_t)2LL), 518);
v16623 = t1363;
int32_t t1364 = v17058;
int32_t t1365 = sub_i32(t1364, ((int32_t)1LL), 519);
v17058 = t1365;
}
}
int32_t t1366 = v16623;
int32_t t1367 = checked_index(t1366, v16589.len, 520);
int32_t t1368 = v16705;
((int32_t *)v16589.data)[t1367] = t1368;
int32_t t1369 = v16623;
int32_t t1370 = add_i32(t1369, ((int32_t)1LL), 521);
int32_t t1371 = checked_index(t1370, v16589.len, 521);
int32_t t1372 = v16728;
((int32_t *)v16589.data)[t1371] = t1372;
int32_t t1373 = v16623;
int32_t t1374 = add_i32(t1373, ((int32_t)2LL), 522);
v16623 = t1374;
}
int32_t t1375 = v16623;
return t1375;
}
int32_t bfcore_type_order(Array v17596, Array v17615, Array v17630) {
int32_t t1376 = v17630.len;
int32_t v17663 = t1376;
int32_t v17691 = ((int32_t)0LL);
int32_t t1377 = v17663;
int32_t t1378 = t1377;
for (int32_t v17708 = ((int32_t)0LL); v17708 < t1378; ++v17708) {
int32_t t1379 = v17708;
int32_t t1380 = mul_i32(t1379, ((int32_t)4LL), 533);
int32_t v17731 = t1380;
int32_t t1381 = v17731;
int32_t t1382 = checked_index(t1381, v17596.len, 534);
int32_t t1383 = ((int32_t *)v17596.data)[t1382];
bool t1384 = t1383 > ((int32_t)65536LL);
if (t1384) {
int32_t t1385 = checked_index(((int32_t)0LL), v17630.len, 535);
int32_t t1386 = v17708;
((int32_t *)v17630.data)[t1385] = t1386;
return ((int32_t)-1LL);
} else {
}
int32_t t1387 = v17731;
int32_t t1388 = add_i32(t1387, ((int32_t)1LL), 537);
int32_t t1389 = checked_index(t1388, v17596.len, 537);
int32_t t1390 = ((int32_t *)v17596.data)[t1389];
bool t1391 = t1390 == ((int32_t)0LL);
if (t1391) {
int32_t t1392 = v17691;
int32_t t1393 = checked_index(t1392, v17630.len, 538);
int32_t t1394 = v17708;
((int32_t *)v17630.data)[t1393] = t1394;
int32_t t1395 = v17691;
int32_t t1396 = add_i32(t1395, ((int32_t)1LL), 539);
v17691 = t1396;
} else {
}
}
int32_t v17902 = ((int32_t)0LL);
for (;;) {
int32_t t1397 = v17902;
int32_t t1398 = v17691;
bool t1399 = t1397 < t1398;
if (!(t1399)) break;
int32_t t1400 = v17902;
int32_t t1401 = checked_index(t1400, v17630.len, 542);
int32_t t1402 = ((int32_t *)v17630.data)[t1401];
int32_t t1403 = mul_i32(t1402, ((int32_t)4LL), 542);
int32_t v17946 = t1403;
int32_t t1404 = v17902;
int32_t t1405 = add_i32(t1404, ((int32_t)1LL), 543);
v17902 = t1405;
int32_t t1406 = v17946;
int32_t t1407 = add_i32(t1406, ((int32_t)2LL), 544);
int32_t t1408 = checked_index(t1407, v17596.len, 544);
int32_t t1409 = ((int32_t *)v17596.data)[t1408];
int32_t v17996 = t1409;
for (;;) {
int32_t t1410 = v17996;
bool t1411 = t1410 >= ((int32_t)0LL);
if (!(t1411)) break;
int32_t t1412 = v17996;
int32_t t1413 = checked_index(t1412, v17615.len, 546);
int32_t t1414 = ((int32_t *)v17615.data)[t1413];
int32_t v18051 = t1414;
int32_t t1415 = v18051;
int32_t t1416 = mul_i32(t1415, ((int32_t)4LL), 547);
int32_t v18085 = t1416;
int32_t t1417 = v18085;
int32_t t1418 = checked_index(t1417, v17596.len, 548);
int32_t t1419 = ((int32_t *)v17596.data)[t1418];
int32_t t1420 = v17946;
int32_t t1421 = checked_index(t1420, v17596.len, 548);
int32_t t1422 = ((int32_t *)v17596.data)[t1421];
int32_t t1423 = sub_i32(((int32_t)65536LL), t1422, 548);
bool t1424 = t1419 > t1423;
if (t1424) {
int32_t t1425 = checked_index(((int32_t)0LL), v17630.len, 549);
int32_t t1426 = v18051;
((int32_t *)v17630.data)[t1425] = t1426;
return ((int32_t)-1LL);
} else {
}
int32_t t1427 = v18085;
int32_t t1428 = checked_index(t1427, v17596.len, 551);
int32_t t1429 = ((int32_t *)v17596.data)[t1428];
int32_t t1430 = v17946;
int32_t t1431 = checked_index(t1430, v17596.len, 551);
int32_t t1432 = ((int32_t *)v17596.data)[t1431];
((int32_t *)v17596.data)[t1428] = add_i32(t1429, t1432, 551);
int32_t t1433 = v18085;
int32_t t1434 = add_i32(t1433, ((int32_t)3LL), 552);
int32_t t1435 = checked_index(t1434, v17596.len, 552);
int32_t t1436 = ((int32_t *)v17596.data)[t1435];
int32_t t1437 = v17946;
int32_t t1438 = add_i32(t1437, ((int32_t)3LL), 552);
int32_t t1439 = checked_index(t1438, v17596.len, 552);
int32_t t1440 = ((int32_t *)v17596.data)[t1439];
bool t1441 = t1436 <= t1440;
if (t1441) {
int32_t t1442 = v18085;
int32_t t1443 = add_i32(t1442, ((int32_t)3LL), 553);
int32_t t1444 = checked_index(t1443, v17596.len, 553);
int32_t t1445 = v17946;
int32_t t1446 = add_i32(t1445, ((int32_t)3LL), 553);
int32_t t1447 = checked_index(t1446, v17596.len, 553);
int32_t t1448 = ((int32_t *)v17596.data)[t1447];
int32_t t1449 = add_i32(t1448, ((int32_t)1LL), 553);
((int32_t *)v17596.data)[t1444] = t1449;
} else {
}
int32_t t1450 = v18085;
int32_t t1451 = add_i32(t1450, ((int32_t)3LL), 554);
int32_t t1452 = checked_index(t1451, v17596.len, 554);
int32_t t1453 = ((int32_t *)v17596.data)[t1452];
bool t1454 = t1453 > ((int32_t)64LL);
if (t1454) {
int32_t t1455 = checked_index(((int32_t)0LL), v17630.len, 555);
int32_t t1456 = v18051;
((int32_t *)v17630.data)[t1455] = t1456;
return ((int32_t)-3LL);
} else {
}
int32_t t1457 = v18085;
int32_t t1458 = add_i32(t1457, ((int32_t)1LL), 557);
int32_t t1459 = checked_index(t1458, v17596.len, 557);
int32_t t1460 = ((int32_t *)v17596.data)[t1459];
((int32_t *)v17596.data)[t1459] = sub_i32(t1460, ((int32_t)1LL), 557);
int32_t t1461 = v18085;
int32_t t1462 = add_i32(t1461, ((int32_t)1LL), 558);
int32_t t1463 = checked_index(t1462, v17596.len, 558);
int32_t t1464 = ((int32_t *)v17596.data)[t1463];
bool t1465 = t1464 == ((int32_t)0LL);
if (t1465) {
int32_t t1466 = v17691;
int32_t t1467 = checked_index(t1466, v17630.len, 559);
int32_t t1468 = v18051;
((int32_t *)v17630.data)[t1467] = t1468;
int32_t t1469 = v17691;
int32_t t1470 = add_i32(t1469, ((int32_t)1LL), 560);
v17691 = t1470;
} else {
}
int32_t t1471 = v17996;
int32_t t1472 = add_i32(t1471, ((int32_t)1LL), 561);
int32_t t1473 = checked_index(t1472, v17615.len, 561);
int32_t t1474 = ((int32_t *)v17615.data)[t1473];
v17996 = t1474;
}
}
int32_t t1475 = v17691;
int32_t t1476 = v17663;
bool t1477 = t1475 < t1476;
if (t1477) {
int32_t t1478 = v17663;
int32_t t1479 = t1478;
for (int32_t v18603 = ((int32_t)0LL); v18603 < t1479; ++v18603) {
int32_t t1480 = v18603;
int32_t t1481 = mul_i32(t1480, ((int32_t)4LL), 564);
int32_t t1482 = add_i32(t1481, ((int32_t)1LL), 564);
int32_t t1483 = checked_index(t1482, v17596.len, 564);
int32_t t1484 = ((int32_t *)v17596.data)[t1483];
bool t1485 = t1484 > ((int32_t)0LL);
if (t1485) {
int32_t t1486 = checked_index(((int32_t)0LL), v17630.len, 565);
int32_t t1487 = v18603;
((int32_t *)v17630.data)[t1486] = t1487;
return ((int32_t)-2LL);
} else {
}
}
} else {
}
return ((int32_t)0LL);
}
int32_t bfcore_declaration(Array v18990, int32_t v19006, Array v19017) {
int32_t v19049 = ((int32_t)4LL);
int32_t v19066 = ((int32_t)5LL);
int32_t t1488 = v19006;
bool t1489 = t1488 != ((int32_t)0LL);
if (t1489) {
v19049 = ((int32_t)6LL);
v19066 = ((int32_t)7LL);
} else {
}
int32_t t1490 = checked_index(((int32_t)0LL), v19017.len, 579);
((int32_t *)v19017.data)[t1490] = ((int32_t)0LL);
int32_t t1491 = checked_index(((int32_t)1LL), v19017.len, 580);
((int32_t *)v19017.data)[t1491] = ((int32_t)-1LL);
int32_t t1492 = checked_index(((int32_t)0LL), v18990.len, 581);
int32_t t1493 = ((int32_t *)v18990.data)[t1492];
bool t1494 = t1493 != ((int32_t)1LL);
bool t1495 = t1494;
if (t1495) {
int32_t t1496 = checked_index(((int32_t)0LL), v18990.len, 581);
int32_t t1497 = ((int32_t *)v18990.data)[t1496];
bool t1498 = t1497 != ((int32_t)2LL);
t1495 = t1498; }
if (t1495) {
return ((int32_t)-1LL);
} else {
}
int32_t t1499 = checked_index(((int32_t)0LL), v19017.len, 583);
((int32_t *)v19017.data)[t1499] = ((int32_t)1LL);
int32_t t1500 = checked_index(((int32_t)1LL), v18990.len, 584);
int32_t t1501 = ((int32_t *)v18990.data)[t1500];
int32_t t1502 = v19049;
bool t1503 = t1501 != t1502;
if (t1503) {
int32_t t1504 = v19049;
int32_t t1505 = sub_i32(0, t1504, 585);
return t1505;
} else {
}
int32_t v19286 = ((int32_t)2LL);
int32_t v19300 = ((int32_t)2LL);
for (;;) {
int32_t t1506 = v19286;
int32_t t1507 = checked_index(t1506, v18990.len, 588);
int32_t t1508 = ((int32_t *)v18990.data)[t1507];
int32_t t1509 = v19066;
bool t1510 = t1508 != t1509;
if (!(t1510)) break;
int32_t t1511 = checked_index(((int32_t)0LL), v19017.len, 589);
int32_t t1512 = v19286;
((int32_t *)v19017.data)[t1511] = t1512;
int32_t t1513 = v19286;
int32_t t1514 = checked_index(t1513, v18990.len, 590);
int32_t t1515 = ((int32_t *)v18990.data)[t1514];
bool t1516 = t1515 != ((int32_t)1LL);
bool t1517 = t1516;
if (t1517) {
int32_t t1518 = v19286;
int32_t t1519 = checked_index(t1518, v18990.len, 590);
int32_t t1520 = ((int32_t *)v18990.data)[t1519];
bool t1521 = t1520 != ((int32_t)2LL);
t1517 = t1521; }
if (t1517) {
return ((int32_t)-1LL);
} else {
}
int32_t t1522 = v19300;
int32_t t1523 = checked_index(t1522, v19017.len, 592);
int32_t t1524 = v19286;
((int32_t *)v19017.data)[t1523] = t1524;
int32_t t1525 = v19286;
int32_t t1526 = add_i32(t1525, ((int32_t)1LL), 593);
v19286 = t1526;
int32_t t1527 = v19300;
int32_t t1528 = add_i32(t1527, ((int32_t)1LL), 594);
int32_t t1529 = checked_index(t1528, v19017.len, 594);
((int32_t *)v19017.data)[t1529] = ((int32_t)-1LL);
int32_t t1530 = v19300;
int32_t t1531 = add_i32(t1530, ((int32_t)2LL), 595);
int32_t t1532 = checked_index(t1531, v19017.len, 595);
((int32_t *)v19017.data)[t1532] = ((int32_t)-1LL);
int32_t t1533 = v19006;
bool t1534 = t1533 != ((int32_t)2LL);
bool t1535 = t1534;
if (!t1535) {
int32_t t1536 = v19286;
int32_t t1537 = checked_index(t1536, v18990.len, 596);
int32_t t1538 = ((int32_t *)v18990.data)[t1537];
bool t1539 = t1538 == ((int32_t)4LL);
t1535 = t1539; }
if (t1535) {
int32_t t1540 = checked_index(((int32_t)0LL), v19017.len, 597);
int32_t t1541 = v19286;
((int32_t *)v19017.data)[t1540] = t1541;
int32_t t1542 = v19006;
bool t1543 = t1542 != ((int32_t)2LL);
bool t1544 = t1543;
if (t1544) {
int32_t t1545 = v19286;
int32_t t1546 = checked_index(t1545, v18990.len, 598);
int32_t t1547 = ((int32_t *)v18990.data)[t1546];
bool t1548 = t1547 != ((int32_t)8LL);
t1544 = t1548; }
if (t1544) {
return ((int32_t)-8LL);
} else {
}
int32_t t1549 = v19286;
int32_t t1550 = add_i32(t1549, ((int32_t)1LL), 600);
v19286 = t1550;
int32_t t1551 = v19300;
int32_t t1552 = add_i32(t1551, ((int32_t)1LL), 601);
int32_t t1553 = checked_index(t1552, v19017.len, 601);
int32_t t1554 = v19286;
((int32_t *)v19017.data)[t1553] = t1554;
int32_t t1555 = v19006;
bool t1556 = t1555 == ((int32_t)0LL);
bool t1557 = t1556;
if (t1557) {
int32_t t1558 = v19286;
int32_t t1559 = checked_index(t1558, v18990.len, 602);
int32_t t1560 = ((int32_t *)v18990.data)[t1559];
bool t1561 = t1560 == ((int32_t)11LL);
t1557 = t1561; }
if (t1557) {
int32_t t1562 = v19286;
int32_t t1563 = add_i32(t1562, ((int32_t)1LL), 603);
v19286 = t1563;
int32_t t1564 = v19286;
int32_t t1565 = checked_index(t1564, v18990.len, 604);
int32_t t1566 = ((int32_t *)v18990.data)[t1565];
bool t1567 = t1566 == ((int32_t)3LL);
if (t1567) {
int32_t t1568 = v19286;
int32_t t1569 = add_i32(t1568, ((int32_t)1LL), 605);
v19286 = t1569;
} else {
}
} else {
}
int32_t t1570 = checked_index(((int32_t)0LL), v19017.len, 606);
int32_t t1571 = v19286;
((int32_t *)v19017.data)[t1570] = t1571;
int32_t t1572 = v19286;
int32_t t1573 = checked_index(t1572, v18990.len, 607);
int32_t t1574 = ((int32_t *)v18990.data)[t1573];
bool t1575 = t1574 != ((int32_t)1LL);
bool t1576 = t1575;
if (t1576) {
int32_t t1577 = v19286;
int32_t t1578 = checked_index(t1577, v18990.len, 607);
int32_t t1579 = ((int32_t *)v18990.data)[t1578];
bool t1580 = t1579 != ((int32_t)2LL);
t1576 = t1580; }
if (t1576) {
return ((int32_t)-1LL);
} else {
}
int32_t t1581 = v19286;
int32_t t1582 = checked_index(t1581, v18990.len, 609);
int32_t t1583 = ((int32_t *)v18990.data)[t1582];
bool t1584 = t1583 == ((int32_t)2LL);
bool v19925 = t1584;
int32_t t1585 = v19286;
int32_t t1586 = add_i32(t1585, ((int32_t)1LL), 610);
v19286 = t1586;
int32_t t1587 = v19006;
bool t1588 = t1587 == ((int32_t)0LL);
bool t1589 = t1588;
if (t1589) {
bool t1590 = v19925;
t1589 = t1590; }
bool t1591 = t1589;
if (t1591) {
int32_t t1592 = v19286;
int32_t t1593 = checked_index(t1592, v18990.len, 611);
int32_t t1594 = ((int32_t *)v18990.data)[t1593];
bool t1595 = t1594 == ((int32_t)14LL);
t1591 = t1595; }
if (t1591) {
int32_t t1596 = v19286;
int32_t t1597 = add_i32(t1596, ((int32_t)1LL), 612);
v19286 = t1597;
int32_t t1598 = checked_index(((int32_t)0LL), v19017.len, 613);
int32_t t1599 = v19286;
((int32_t *)v19017.data)[t1598] = t1599;
int32_t t1600 = v19286;
int32_t t1601 = checked_index(t1600, v18990.len, 614);
int32_t t1602 = ((int32_t *)v18990.data)[t1601];
bool t1603 = t1602 != ((int32_t)1LL);
bool t1604 = t1603;
if (t1604) {
int32_t t1605 = v19286;
int32_t t1606 = checked_index(t1605, v18990.len, 614);
int32_t t1607 = ((int32_t *)v18990.data)[t1606];
bool t1608 = t1607 != ((int32_t)2LL);
t1604 = t1608; }
if (t1604) {
return ((int32_t)-1LL);
} else {
}
int32_t t1609 = v19286;
int32_t t1610 = add_i32(t1609, ((int32_t)1LL), 616);
v19286 = t1610;
int32_t t1611 = checked_index(((int32_t)0LL), v19017.len, 617);
int32_t t1612 = v19286;
((int32_t *)v19017.data)[t1611] = t1612;
int32_t t1613 = v19286;
int32_t t1614 = checked_index(t1613, v18990.len, 618);
int32_t t1615 = ((int32_t *)v18990.data)[t1614];
bool t1616 = t1615 != ((int32_t)15LL);
if (t1616) {
return ((int32_t)-15LL);
} else {
}
int32_t t1617 = v19286;
int32_t t1618 = add_i32(t1617, ((int32_t)1LL), 620);
v19286 = t1618;
} else {
}
int32_t t1619 = v19006;
bool t1620 = t1619 == ((int32_t)0LL);
bool t1621 = t1620;
if (t1621) {
int32_t t1622 = v19286;
int32_t t1623 = checked_index(t1622, v18990.len, 621);
int32_t t1624 = ((int32_t *)v18990.data)[t1623];
bool t1625 = t1624 == ((int32_t)12LL);
t1621 = t1625; }
if (t1621) {
int32_t t1626 = v19286;
int32_t t1627 = add_i32(t1626, ((int32_t)1LL), 622);
v19286 = t1627;
int32_t t1628 = checked_index(((int32_t)0LL), v19017.len, 623);
int32_t t1629 = v19286;
((int32_t *)v19017.data)[t1628] = t1629;
int32_t t1630 = v19286;
int32_t t1631 = checked_index(t1630, v18990.len, 624);
int32_t t1632 = ((int32_t *)v18990.data)[t1631];
bool t1633 = t1632 != ((int32_t)13LL);
if (t1633) {
return ((int32_t)-13LL);
} else {
}
int32_t t1634 = v19286;
int32_t t1635 = add_i32(t1634, ((int32_t)1LL), 626);
v19286 = t1635;
} else {
}
int32_t t1636 = v19300;
int32_t t1637 = add_i32(t1636, ((int32_t)2LL), 627);
int32_t t1638 = checked_index(t1637, v19017.len, 627);
int32_t t1639 = v19286;
((int32_t *)v19017.data)[t1638] = t1639;
int32_t t1640 = v19006;
bool t1641 = t1640 == ((int32_t)2LL);
if (t1641) {
int32_t t1642 = checked_index(((int32_t)0LL), v19017.len, 629);
int32_t t1643 = v19286;
((int32_t *)v19017.data)[t1642] = t1643;
int32_t t1644 = v19286;
int32_t t1645 = checked_index(t1644, v18990.len, 630);
int32_t t1646 = ((int32_t *)v18990.data)[t1645];
bool t1647 = t1646 != ((int32_t)5LL);
if (t1647) {
return ((int32_t)-5LL);
} else {
}
int32_t t1648 = v19286;
int32_t t1649 = add_i32(t1648, ((int32_t)1LL), 632);
v19286 = t1649;
} else {
}
} else {
}
int32_t t1650 = v19300;
int32_t t1651 = add_i32(t1650, ((int32_t)3LL), 633);
v19300 = t1651;
int32_t t1652 = v19286;
int32_t t1653 = checked_index(t1652, v18990.len, 634);
int32_t t1654 = ((int32_t *)v18990.data)[t1653];
bool t1655 = t1654 != ((int32_t)9LL);
bool t1656 = t1655;
if (t1656) {
int32_t t1657 = v19006;
bool t1658 = t1657 != ((int32_t)0LL);
bool t1659 = t1658;
if (t1659) {
int32_t t1660 = v19286;
int32_t t1661 = checked_index(t1660, v18990.len, 634);
int32_t t1662 = ((int32_t *)v18990.data)[t1661];
bool t1663 = t1662 == ((int32_t)10LL);
t1659 = t1663; }
bool t1664 = !(t1659);
t1656 = t1664; }
if (t1656) {
break;
} else {
}
int32_t t1665 = v19286;
int32_t t1666 = add_i32(t1665, ((int32_t)1LL), 636);
v19286 = t1666;
int32_t t1667 = v19006;
bool t1668 = t1667 != ((int32_t)0LL);
bool t1669 = t1668;
if (t1669) {
int32_t t1670 = v19286;
int32_t t1671 = checked_index(t1670, v18990.len, 637);
int32_t t1672 = ((int32_t *)v18990.data)[t1671];
bool t1673 = t1672 == ((int32_t)10LL);
t1669 = t1673; }
if (t1669) {
int32_t t1674 = v19286;
int32_t t1675 = add_i32(t1674, ((int32_t)1LL), 638);
v19286 = t1675;
} else {
}
}
int32_t t1676 = checked_index(((int32_t)0LL), v19017.len, 639);
int32_t t1677 = v19286;
((int32_t *)v19017.data)[t1676] = t1677;
int32_t t1678 = v19286;
int32_t t1679 = checked_index(t1678, v18990.len, 640);
int32_t t1680 = ((int32_t *)v18990.data)[t1679];
int32_t t1681 = v19066;
bool t1682 = t1680 != t1681;
if (t1682) {
int32_t t1683 = v19066;
int32_t t1684 = sub_i32(0, t1683, 641);
return t1684;
} else {
}
int32_t t1685 = v19286;
int32_t t1686 = add_i32(t1685, ((int32_t)1LL), 642);
v19286 = t1686;
int32_t t1687 = v19006;
bool t1688 = t1687 == ((int32_t)0LL);
bool t1689 = t1688;
if (t1689) {
int32_t t1690 = v19286;
int32_t t1691 = checked_index(t1690, v18990.len, 643);
int32_t t1692 = ((int32_t *)v18990.data)[t1691];
bool t1693 = t1692 == ((int32_t)8LL);
t1689 = t1693; }
if (t1689) {
int32_t t1694 = v19286;
int32_t t1695 = add_i32(t1694, ((int32_t)1LL), 644);
v19286 = t1695;
int32_t t1696 = checked_index(((int32_t)0LL), v19017.len, 645);
int32_t t1697 = v19286;
((int32_t *)v19017.data)[t1696] = t1697;
int32_t t1698 = v19286;
int32_t t1699 = checked_index(t1698, v18990.len, 646);
int32_t t1700 = ((int32_t *)v18990.data)[t1699];
bool t1701 = t1700 != ((int32_t)1LL);
bool t1702 = t1701;
if (t1702) {
int32_t t1703 = v19286;
int32_t t1704 = checked_index(t1703, v18990.len, 646);
int32_t t1705 = ((int32_t *)v18990.data)[t1704];
bool t1706 = t1705 != ((int32_t)2LL);
t1702 = t1706; }
if (t1702) {
return ((int32_t)-1LL);
} else {
}
int32_t t1707 = checked_index(((int32_t)1LL), v19017.len, 648);
int32_t t1708 = v19286;
((int32_t *)v19017.data)[t1707] = t1708;
int32_t t1709 = v19286;
int32_t t1710 = add_i32(t1709, ((int32_t)1LL), 649);
v19286 = t1710;
} else {
}
int32_t t1711 = checked_index(((int32_t)0LL), v19017.len, 650);
int32_t t1712 = v19286;
((int32_t *)v19017.data)[t1711] = t1712;
int32_t t1713 = v19300;
return t1713;
}
int32_t bfcore_api(Array v21215, Array v21225, Array v21240) {
int32_t v21272 = ((int32_t)0LL);
int32_t v21286 = ((int32_t)0LL);
int32_t v21300 = ((int32_t)0LL);
for (;;) {
int32_t t1714 = v21272;
int32_t t1715 = v21225.len;
bool t1716 = t1714 < t1715;
if (!(t1716)) break;
int32_t t1717 = v21272;
int32_t t1718 = checked_index(t1717, v21225.len, 660);
int32_t t1719 = ((int32_t *)v21225.data)[t1718];
int32_t v21354 = t1719;
int32_t t1720 = v21272;
int32_t t1721 = add_i32(t1720, ((int32_t)1LL), 661);
int32_t t1722 = checked_index(t1721, v21225.len, 661);
int32_t t1723 = ((int32_t *)v21225.data)[t1722];
int32_t v21379 = t1723;
int32_t t1724 = v21354;
int32_t t1725 = bf_text_octet(v21215, t1724, 662);
int32_t v21408 = t1725;
int32_t t1726 = v21408;
bool t1727 = t1726 == ((int32_t)123LL);
if (t1727) {
int32_t t1728 = v21300;
int32_t t1729 = add_i32(t1728, ((int32_t)1LL), 664);
v21300 = t1729;
} else {
int32_t t1730 = v21408;
bool t1731 = t1730 == ((int32_t)125LL);
if (t1731) {
int32_t t1732 = v21300;
int32_t t1733 = sub_i32(t1732, ((int32_t)1LL), 666);
v21300 = t1733;
} else {
}
}
int32_t v21531 = ((int32_t)0LL);
int32_t t1734 = v21300;
bool t1735 = t1734 == ((int32_t)0LL);
if (t1735) {
int32_t t1736 = v21408;
bool t1737 = t1736 == ((int32_t)102LL);
bool t1738 = t1737;
if (t1738) {
int32_t t1739 = v21379;
int32_t t1740 = v21354;
int32_t t1741 = add_i32(t1740, ((int32_t)2LL), 669);
bool t1742 = t1739 == t1741;
t1738 = t1742; }
bool t1743 = t1738;
if (t1743) {
int32_t t1744 = v21354;
int32_t t1745 = add_i32(t1744, ((int32_t)1LL), 669);
int32_t t1746 = bf_text_octet(v21215, t1745, 669);
bool t1747 = t1746 == ((int32_t)110LL);
t1743 = t1747; }
if (t1743) {
v21531 = ((int32_t)1LL);
} else {
int32_t t1748 = v21408;
bool t1749 = t1748 == ((int32_t)115LL);
bool t1750 = t1749;
if (t1750) {
int32_t t1751 = v21379;
int32_t t1752 = v21354;
int32_t t1753 = add_i32(t1752, ((int32_t)6LL), 671);
bool t1754 = t1751 == t1753;
t1750 = t1754; }
bool t1755 = t1750;
if (t1755) {
int32_t t1756 = v21354;
int32_t t1757 = add_i32(t1756, ((int32_t)1LL), 671);
int32_t t1758 = bf_text_octet(v21215, t1757, 671);
bool t1759 = t1758 == ((int32_t)116LL);
t1755 = t1759; }
bool t1760 = t1755;
if (t1760) {
int32_t t1761 = v21354;
int32_t t1762 = add_i32(t1761, ((int32_t)2LL), 671);
int32_t t1763 = bf_text_octet(v21215, t1762, 671);
bool t1764 = t1763 == ((int32_t)114LL);
t1760 = t1764; }
bool t1765 = t1760;
if (t1765) {
int32_t t1766 = v21354;
int32_t t1767 = add_i32(t1766, ((int32_t)3LL), 671);
int32_t t1768 = bf_text_octet(v21215, t1767, 671);
bool t1769 = t1768 == ((int32_t)117LL);
t1765 = t1769; }
bool t1770 = t1765;
if (t1770) {
int32_t t1771 = v21354;
int32_t t1772 = add_i32(t1771, ((int32_t)4LL), 671);
int32_t t1773 = bf_text_octet(v21215, t1772, 671);
bool t1774 = t1773 == ((int32_t)99LL);
t1770 = t1774; }
bool t1775 = t1770;
if (t1775) {
int32_t t1776 = v21354;
int32_t t1777 = add_i32(t1776, ((int32_t)5LL), 671);
int32_t t1778 = bf_text_octet(v21215, t1777, 671);
bool t1779 = t1778 == ((int32_t)116LL);
t1775 = t1779; }
if (t1775) {
v21531 = ((int32_t)2LL);
} else {
int32_t t1780 = v21408;
bool t1781 = t1780 == ((int32_t)101LL);
bool t1782 = t1781;
if (t1782) {
int32_t t1783 = v21379;
int32_t t1784 = v21354;
int32_t t1785 = add_i32(t1784, ((int32_t)4LL), 673);
bool t1786 = t1783 == t1785;
t1782 = t1786; }
bool t1787 = t1782;
if (t1787) {
int32_t t1788 = v21354;
int32_t t1789 = add_i32(t1788, ((int32_t)1LL), 673);
int32_t t1790 = bf_text_octet(v21215, t1789, 673);
bool t1791 = t1790 == ((int32_t)110LL);
t1787 = t1791; }
bool t1792 = t1787;
if (t1792) {
int32_t t1793 = v21354;
int32_t t1794 = add_i32(t1793, ((int32_t)2LL), 673);
int32_t t1795 = bf_text_octet(v21215, t1794, 673);
bool t1796 = t1795 == ((int32_t)117LL);
t1792 = t1796; }
bool t1797 = t1792;
if (t1797) {
int32_t t1798 = v21354;
int32_t t1799 = add_i32(t1798, ((int32_t)3LL), 673);
int32_t t1800 = bf_text_octet(v21215, t1799, 673);
bool t1801 = t1800 == ((int32_t)109LL);
t1797 = t1801; }
if (t1797) {
v21531 = ((int32_t)3LL);
} else {
}
}
}
} else {
}
int32_t t1802 = v21531;
bool t1803 = t1802 != ((int32_t)0LL);
if (t1803) {
int32_t t1804 = v21379;
int32_t v22058 = t1804;
int32_t t1805 = v21272;
int32_t t1806 = add_i32(t1805, ((int32_t)2LL), 677);
int32_t v22082 = t1806;
for (;;) {
int32_t t1807 = v22082;
int32_t t1808 = v21225.len;
bool t1809 = t1807 < t1808;
if (!(t1809)) break;
int32_t t1810 = v22082;
int32_t t1811 = checked_index(t1810, v21225.len, 679);
int32_t t1812 = ((int32_t *)v21225.data)[t1811];
int32_t v22151 = t1812;
int32_t t1813 = v22082;
int32_t t1814 = add_i32(t1813, ((int32_t)1LL), 680);
int32_t t1815 = checked_index(t1814, v21225.len, 680);
int32_t t1816 = ((int32_t *)v21225.data)[t1815];
int32_t v22185 = t1816;
int32_t t1817 = v22151;
int32_t t1818 = bf_text_octet(v21215, t1817, 681);
bool t1819 = t1818 == ((int32_t)123LL);
if (t1819) {
break;
} else {
}
int32_t t1820 = v22151;
int32_t t1821 = bf_text_octet(v21215, t1820, 683);
bool t1822 = t1821 == ((int32_t)58LL);
bool t1823 = t1822;
if (t1823) {
int32_t t1824 = v22185;
int32_t t1825 = v22151;
int32_t t1826 = add_i32(t1825, ((int32_t)1LL), 683);
bool t1827 = t1824 == t1826;
t1823 = t1827; }
if (t1823) {
int32_t t1828 = v22185;
int32_t v22352 = t1828;
for (;;) {
int32_t t1829 = v22352;
int32_t t1830 = bf_text_length(v21215, 685);
bool t1831 = t1829 < t1830;
bool t1832 = t1831;
if (t1832) {
int32_t t1833 = v22352;
int32_t t1834 = bf_text_octet(v21215, t1833, 685);
bool t1835 = t1834 == ((int32_t)32LL);
bool t1836 = t1835;
if (!t1836) {
int32_t t1837 = v22352;
int32_t t1838 = bf_text_octet(v21215, t1837, 685);
bool t1839 = t1838 == ((int32_t)9LL);
t1836 = t1839; }
t1832 = t1836; }
if (!(t1832)) break;
int32_t t1840 = v22352;
int32_t t1841 = add_i32(t1840, ((int32_t)1LL), 686);
v22352 = t1841;
}
int32_t t1842 = v22352;
int32_t t1843 = bf_text_length(v21215, 687);
bool t1844 = t1842 == t1843;
bool t1845 = t1844;
if (!t1845) {
int32_t t1846 = v22352;
int32_t t1847 = bf_text_octet(v21215, t1846, 687);
bool t1848 = t1847 == ((int32_t)10LL);
t1845 = t1848; }
bool t1849 = t1845;
if (!t1849) {
int32_t t1850 = v22352;
int32_t t1851 = bf_text_octet(v21215, t1850, 687);
bool t1852 = t1851 == ((int32_t)13LL);
t1849 = t1852; }
bool t1853 = t1849;
if (!t1853) {
int32_t t1854 = v22352;
int32_t t1855 = bf_text_octet(v21215, t1854, 687);
bool t1856 = t1855 == ((int32_t)47LL);
t1853 = t1856; }
if (t1853) {
break;
} else {
}
} else {
}
int32_t t1857 = v22185;
v22058 = t1857;
int32_t t1858 = v22082;
int32_t t1859 = add_i32(t1858, ((int32_t)2LL), 690);
v22082 = t1859;
}
int32_t t1860 = v21286;
int32_t t1861 = checked_index(t1860, v21240.len, 691);
int32_t t1862 = v21531;
((int32_t *)v21240.data)[t1861] = t1862;
int32_t t1863 = v21286;
int32_t t1864 = add_i32(t1863, ((int32_t)1LL), 692);
int32_t t1865 = checked_index(t1864, v21240.len, 692);
int32_t t1866 = v21354;
((int32_t *)v21240.data)[t1865] = t1866;
int32_t t1867 = v21286;
int32_t t1868 = add_i32(t1867, ((int32_t)2LL), 693);
int32_t t1869 = checked_index(t1868, v21240.len, 693);
int32_t t1870 = v22058;
((int32_t *)v21240.data)[t1869] = t1870;
int32_t t1871 = v21286;
int32_t t1872 = add_i32(t1871, ((int32_t)3LL), 694);
v21286 = t1872;
} else {
}
int32_t t1873 = v21272;
int32_t t1874 = add_i32(t1873, ((int32_t)2LL), 695);
v21272 = t1874;
}
int32_t t1875 = v21286;
return t1875;
}
int32_t bfcore_binding(Array v23191, int32_t v23207, Array v23223) {
int32_t t1876 = checked_index(((int32_t)0LL), v23223.len, 704);
((int32_t *)v23223.data)[t1876] = ((int32_t)0LL);
int32_t t1877 = checked_index(((int32_t)1LL), v23223.len, 705);
((int32_t *)v23223.data)[t1877] = ((int32_t)0LL);
int32_t t1878 = checked_index(((int32_t)2LL), v23223.len, 706);
((int32_t *)v23223.data)[t1878] = ((int32_t)0LL);
int32_t t1879 = checked_index(((int32_t)3LL), v23223.len, 707);
((int32_t *)v23223.data)[t1879] = ((int32_t)0LL);
int32_t t1880 = checked_index(((int32_t)0LL), v23191.len, 708);
int32_t t1881 = ((int32_t *)v23191.data)[t1880];
bool t1882 = t1881 != ((int32_t)1LL);
bool t1883 = t1882;
if (t1883) {
int32_t t1884 = checked_index(((int32_t)0LL), v23191.len, 708);
int32_t t1885 = ((int32_t *)v23191.data)[t1884];
bool t1886 = t1885 != ((int32_t)2LL);
t1883 = t1886; }
if (t1883) {
return ((int32_t)-1LL);
} else {
}
int32_t v23375 = ((int32_t)1LL);
bool v23389 = false;
int32_t t1887 = v23375;
int32_t t1888 = checked_index(t1887, v23191.len, 712);
int32_t t1889 = ((int32_t *)v23191.data)[t1888];
bool t1890 = t1889 == ((int32_t)8LL);
if (t1890) {
int32_t t1891 = v23375;
int32_t t1892 = add_i32(t1891, ((int32_t)1LL), 713);
v23375 = t1892;
int32_t t1893 = checked_index(((int32_t)1LL), v23223.len, 714);
int32_t t1894 = v23375;
((int32_t *)v23223.data)[t1893] = t1894;
int32_t t1895 = v23375;
int32_t t1896 = checked_index(t1895, v23191.len, 715);
int32_t t1897 = ((int32_t *)v23191.data)[t1896];
bool t1898 = t1897 == ((int32_t)11LL);
if (t1898) {
int32_t t1899 = v23375;
int32_t t1900 = add_i32(t1899, ((int32_t)1LL), 716);
v23375 = t1900;
int32_t t1901 = v23375;
int32_t t1902 = checked_index(t1901, v23191.len, 717);
int32_t t1903 = ((int32_t *)v23191.data)[t1902];
bool t1904 = t1903 == ((int32_t)3LL);
if (t1904) {
int32_t t1905 = v23375;
int32_t t1906 = add_i32(t1905, ((int32_t)1LL), 718);
v23375 = t1906;
} else {
}
} else {
}
int32_t t1907 = checked_index(((int32_t)0LL), v23223.len, 719);
int32_t t1908 = v23375;
((int32_t *)v23223.data)[t1907] = t1908;
int32_t t1909 = v23375;
int32_t t1910 = checked_index(t1909, v23191.len, 720);
int32_t t1911 = ((int32_t *)v23191.data)[t1910];
bool t1912 = t1911 != ((int32_t)1LL);
bool t1913 = t1912;
if (t1913) {
int32_t t1914 = v23375;
int32_t t1915 = checked_index(t1914, v23191.len, 720);
int32_t t1916 = ((int32_t *)v23191.data)[t1915];
bool t1917 = t1916 != ((int32_t)2LL);
t1913 = t1917; }
if (t1913) {
return ((int32_t)-1LL);
} else {
}
int32_t t1918 = v23375;
int32_t t1919 = checked_index(t1918, v23191.len, 722);
int32_t t1920 = ((int32_t *)v23191.data)[t1919];
bool t1921 = t1920 == ((int32_t)2LL);
bool v23659 = t1921;
int32_t t1922 = v23375;
int32_t t1923 = add_i32(t1922, ((int32_t)1LL), 723);
v23375 = t1923;
bool t1924 = v23659;
bool t1925 = t1924;
if (t1925) {
int32_t t1926 = v23375;
int32_t t1927 = checked_index(t1926, v23191.len, 724);
int32_t t1928 = ((int32_t *)v23191.data)[t1927];
bool t1929 = t1928 == ((int32_t)14LL);
t1925 = t1929; }
if (t1925) {
int32_t t1930 = v23375;
int32_t t1931 = add_i32(t1930, ((int32_t)1LL), 725);
v23375 = t1931;
int32_t t1932 = checked_index(((int32_t)0LL), v23223.len, 726);
int32_t t1933 = v23375;
((int32_t *)v23223.data)[t1932] = t1933;
int32_t t1934 = v23375;
int32_t t1935 = checked_index(t1934, v23191.len, 727);
int32_t t1936 = ((int32_t *)v23191.data)[t1935];
bool t1937 = t1936 != ((int32_t)1LL);
bool t1938 = t1937;
if (t1938) {
int32_t t1939 = v23375;
int32_t t1940 = checked_index(t1939, v23191.len, 727);
int32_t t1941 = ((int32_t *)v23191.data)[t1940];
bool t1942 = t1941 != ((int32_t)2LL);
t1938 = t1942; }
if (t1938) {
return ((int32_t)-1LL);
} else {
}
int32_t t1943 = v23375;
int32_t t1944 = add_i32(t1943, ((int32_t)1LL), 729);
v23375 = t1944;
int32_t t1945 = checked_index(((int32_t)0LL), v23223.len, 730);
int32_t t1946 = v23375;
((int32_t *)v23223.data)[t1945] = t1946;
int32_t t1947 = v23375;
int32_t t1948 = checked_index(t1947, v23191.len, 731);
int32_t t1949 = ((int32_t *)v23191.data)[t1948];
bool t1950 = t1949 == ((int32_t)19LL);
v23389 = t1950;
bool t1951 = v23389;
bool t1952 = !(t1951);
bool t1953 = t1952;
if (t1953) {
int32_t t1954 = v23375;
int32_t t1955 = checked_index(t1954, v23191.len, 732);
int32_t t1956 = ((int32_t *)v23191.data)[t1955];
bool t1957 = t1956 != ((int32_t)15LL);
t1953 = t1957; }
if (t1953) {
return ((int32_t)-15LL);
} else {
}
int32_t t1958 = v23375;
int32_t t1959 = add_i32(t1958, ((int32_t)1LL), 734);
v23375 = t1959;
} else {
}
bool t1960 = v23389;
bool t1961 = !(t1960);
bool t1962 = t1961;
if (t1962) {
int32_t t1963 = v23375;
int32_t t1964 = checked_index(t1963, v23191.len, 735);
int32_t t1965 = ((int32_t *)v23191.data)[t1964];
bool t1966 = t1965 == ((int32_t)12LL);
t1962 = t1966; }
if (t1962) {
int32_t t1967 = v23375;
int32_t t1968 = add_i32(t1967, ((int32_t)1LL), 736);
v23375 = t1968;
int32_t t1969 = checked_index(((int32_t)0LL), v23223.len, 737);
int32_t t1970 = v23375;
((int32_t *)v23223.data)[t1969] = t1970;
int32_t t1971 = v23375;
int32_t t1972 = checked_index(t1971, v23191.len, 738);
int32_t t1973 = ((int32_t *)v23191.data)[t1972];
bool t1974 = t1973 != ((int32_t)13LL);
if (t1974) {
return ((int32_t)-13LL);
} else {
}
int32_t t1975 = v23375;
int32_t t1976 = add_i32(t1975, ((int32_t)1LL), 740);
v23375 = t1976;
} else {
}
int32_t t1977 = checked_index(((int32_t)2LL), v23223.len, 741);
int32_t t1978 = v23375;
((int32_t *)v23223.data)[t1977] = t1978;
} else {
}
bool t1979 = v23389;
bool t1980 = !(t1979);
if (t1980) {
int32_t t1981 = checked_index(((int32_t)0LL), v23223.len, 743);
int32_t t1982 = v23375;
((int32_t *)v23223.data)[t1981] = t1982;
int32_t t1983 = v23375;
int32_t t1984 = checked_index(t1983, v23191.len, 744);
int32_t t1985 = ((int32_t *)v23191.data)[t1984];
bool t1986 = t1985 != ((int32_t)17LL);
if (t1986) {
return ((int32_t)-17LL);
} else {
}
int32_t t1987 = v23375;
int32_t t1988 = add_i32(t1987, ((int32_t)1LL), 746);
v23375 = t1988;
} else {
}
int32_t t1989 = v23375;
int32_t t1990 = checked_index(t1989, v23191.len, 747);
int32_t t1991 = ((int32_t *)v23191.data)[t1990];
bool t1992 = t1991 == ((int32_t)18LL);
if (t1992) {
int32_t t1993 = checked_index(((int32_t)0LL), v23223.len, 748);
int32_t t1994 = v23375;
((int32_t *)v23223.data)[t1993] = t1994;
int32_t t1995 = v23207;
bool t1996 = t1995 == ((int32_t)0LL);
bool t1997 = t1996;
if (!t1997) {
int32_t t1998 = checked_index(((int32_t)1LL), v23223.len, 749);
int32_t t1999 = ((int32_t *)v23223.data)[t1998];
bool t2000 = t1999 != ((int32_t)0LL);
t1997 = t2000; }
if (t1997) {
return ((int32_t)-18LL);
} else {
}
int32_t t2001 = checked_index(((int32_t)3LL), v23223.len, 751);
((int32_t *)v23223.data)[t2001] = ((int32_t)1LL);
int32_t t2002 = v23375;
int32_t t2003 = add_i32(t2002, ((int32_t)1LL), 752);
v23375 = t2003;
} else {
}
int32_t t2004 = v23375;
return t2004;
}
int32_t bfcore_body_step(int32_t v24839, int32_t v24847, int32_t v24855, Array v24863) {
int32_t t2005 = checked_index(((int32_t)0LL), v24863.len, 761);
int32_t t2006 = ((int32_t *)v24863.data)[t2005];
int32_t v24896 = t2006;
int32_t t2007 = checked_index(((int32_t)2LL), v24863.len, 762);
((int32_t *)v24863.data)[t2007] = ((int32_t)0LL);
int32_t t2008 = v24896;
bool t2009 = t2008 == ((int32_t)0LL);
if (t2009) {
int32_t t2010 = v24839;
bool t2011 = t2010 != ((int32_t)6LL);
if (t2011) {
return ((int32_t)-6LL);
} else {
}
int32_t t2012 = checked_index(((int32_t)0LL), v24863.len, 766);
((int32_t *)v24863.data)[t2012] = ((int32_t)1LL);
int32_t t2013 = checked_index(((int32_t)2LL), v24863.len, 767);
((int32_t *)v24863.data)[t2013] = ((int32_t)1LL);
return ((int32_t)1LL);
} else {
}
int32_t t2014 = v24896;
bool t2015 = t2014 == ((int32_t)3LL);
if (t2015) {
int32_t t2016 = checked_index(((int32_t)0LL), v24863.len, 770);
((int32_t *)v24863.data)[t2016] = ((int32_t)2LL);
int32_t t2017 = v24839;
bool t2018 = t2017 == ((int32_t)38LL);
if (t2018) {
int32_t t2019 = checked_index(((int32_t)2LL), v24863.len, 772);
((int32_t *)v24863.data)[t2019] = ((int32_t)1LL);
return ((int32_t)18LL);
} else {
}
return ((int32_t)19LL);
} else {
}
int32_t t2020 = v24896;
bool t2021 = t2020 == ((int32_t)4LL);
if (t2021) {
int32_t t2022 = checked_index(((int32_t)0LL), v24863.len, 776);
((int32_t *)v24863.data)[t2022] = ((int32_t)1LL);
int32_t t2023 = checked_index(((int32_t)2LL), v24863.len, 777);
((int32_t *)v24863.data)[t2023] = ((int32_t)1LL);
int32_t t2024 = v24839;
bool t2025 = t2024 == ((int32_t)39LL);
if (t2025) {
return ((int32_t)20LL);
} else {
}
int32_t t2026 = v24839;
bool t2027 = t2026 == ((int32_t)40LL);
if (t2027) {
return ((int32_t)21LL);
} else {
}
return ((int32_t)-39LL);
} else {
}
int32_t t2028 = v24896;
bool t2029 = t2028 == ((int32_t)5LL);
if (t2029) {
int32_t t2030 = checked_index(((int32_t)0LL), v24863.len, 784);
((int32_t *)v24863.data)[t2030] = ((int32_t)1LL);
int32_t t2031 = v24839;
bool t2032 = t2031 == ((int32_t)41LL);
if (t2032) {
int32_t t2033 = checked_index(((int32_t)2LL), v24863.len, 786);
((int32_t *)v24863.data)[t2033] = ((int32_t)1LL);
return ((int32_t)22LL);
} else {
}
int32_t t2034 = v24839;
bool t2035 = t2034 == ((int32_t)42LL);
if (t2035) {
int32_t t2036 = checked_index(((int32_t)2LL), v24863.len, 789);
((int32_t *)v24863.data)[t2036] = ((int32_t)1LL);
int32_t t2037 = v24847;
bool t2038 = t2037 == ((int32_t)20LL);
if (t2038) {
int32_t t2039 = checked_index(((int32_t)2LL), v24863.len, 791);
((int32_t *)v24863.data)[t2039] = ((int32_t)2LL);
return ((int32_t)22LL);
} else {
}
return ((int32_t)23LL);
} else {
}
int32_t t2040 = v24839;
bool t2041 = t2040 == ((int32_t)43LL);
if (t2041) {
return ((int32_t)24LL);
} else {
}
return ((int32_t)25LL);
} else {
}
int32_t t2042 = v24839;
bool t2043 = t2042 == ((int32_t)7LL);
if (t2043) {
int32_t t2044 = checked_index(((int32_t)2LL), v24863.len, 798);
((int32_t *)v24863.data)[t2044] = ((int32_t)1LL);
return ((int32_t)0LL);
} else {
}
int32_t t2045 = v24839;
bool t2046 = t2045 == ((int32_t)10LL);
if (t2046) {
int32_t t2047 = checked_index(((int32_t)0LL), v24863.len, 801);
((int32_t *)v24863.data)[t2047] = ((int32_t)1LL);
int32_t t2048 = checked_index(((int32_t)2LL), v24863.len, 802);
((int32_t *)v24863.data)[t2048] = ((int32_t)1LL);
return ((int32_t)1LL);
} else {
}
int32_t t2049 = v24896;
bool t2050 = t2049 == ((int32_t)2LL);
if (t2050) {
return ((int32_t)-10LL);
} else {
}
int32_t t2051 = v24839;
bool t2052 = t2051 == ((int32_t)0LL);
if (t2052) {
return ((int32_t)-7LL);
} else {
}
int32_t t2053 = checked_index(((int32_t)2LL), v24863.len, 808);
((int32_t *)v24863.data)[t2053] = ((int32_t)1LL);
int32_t t2054 = v24839;
bool t2055 = t2054 == ((int32_t)20LL);
if (t2055) {
int32_t t2056 = checked_index(((int32_t)1LL), v24863.len, 810);
int32_t t2057 = ((int32_t *)v24863.data)[t2056];
((int32_t *)v24863.data)[t2056] = add_i32(t2057, ((int32_t)1LL), 810);
return ((int32_t)2LL);
} else {
}
int32_t t2058 = v24839;
bool t2059 = t2058 == ((int32_t)21LL);
if (t2059) {
return ((int32_t)3LL);
} else {
}
int32_t t2060 = v24839;
bool t2061 = t2060 == ((int32_t)28LL);
if (t2061) {
return ((int32_t)8LL);
} else {
}
int32_t t2062 = v24839;
bool t2063 = t2062 == ((int32_t)29LL);
if (t2063) {
return ((int32_t)9LL);
} else {
}
int32_t t2064 = v24839;
bool t2065 = t2064 == ((int32_t)30LL);
if (t2065) {
int32_t t2066 = v24847;
bool t2067 = t2066 != ((int32_t)1LL);
bool t2068 = t2067;
if (t2068) {
int32_t t2069 = v24847;
bool t2070 = t2069 != ((int32_t)2LL);
t2068 = t2070; }
bool t2071 = t2068;
if (t2071) {
int32_t t2072 = v24847;
bool t2073 = t2072 != ((int32_t)34LL);
t2071 = t2073; }
bool t2074 = t2071;
if (t2074) {
int32_t t2075 = v24847;
bool t2076 = t2075 != ((int32_t)35LL);
t2074 = t2076; }
if (t2074) {
return ((int32_t)-1LL);
} else {
}
int32_t t2077 = v24855;
bool t2078 = t2077 != ((int32_t)31LL);
if (t2078) {
return ((int32_t)-31LL);
} else {
}
int32_t t2079 = checked_index(((int32_t)0LL), v24863.len, 823);
((int32_t *)v24863.data)[t2079] = ((int32_t)4LL);
int32_t t2080 = checked_index(((int32_t)2LL), v24863.len, 824);
((int32_t *)v24863.data)[t2080] = ((int32_t)3LL);
return ((int32_t)10LL);
} else {
}
int32_t t2081 = checked_index(((int32_t)0LL), v24863.len, 826);
((int32_t *)v24863.data)[t2081] = ((int32_t)2LL);
int32_t t2082 = v24839;
bool t2083 = t2082 == ((int32_t)22LL);
bool t2084 = t2083;
if (!t2084) {
int32_t t2085 = v24839;
bool t2086 = t2085 == ((int32_t)3LL);
t2084 = t2086; }
bool t2087 = t2084;
if (!t2087) {
int32_t t2088 = v24839;
bool t2089 = t2088 == ((int32_t)23LL);
t2087 = t2089; }
if (t2087) {
int32_t t2090 = checked_index(((int32_t)2LL), v24863.len, 828);
((int32_t *)v24863.data)[t2090] = ((int32_t)0LL);
return ((int32_t)4LL);
} else {
}
int32_t t2091 = v24839;
bool t2092 = t2091 == ((int32_t)24LL);
if (t2092) {
int32_t t2093 = v24847;
bool t2094 = t2093 == ((int32_t)7LL);
bool t2095 = t2094;
if (!t2095) {
int32_t t2096 = v24847;
bool t2097 = t2096 == ((int32_t)10LL);
t2095 = t2097; }
if (t2095) {
return ((int32_t)5LL);
} else {
}
return ((int32_t)6LL);
} else {
}
int32_t t2098 = v24839;
bool t2099 = t2098 == ((int32_t)25LL);
bool t2100 = t2099;
if (!t2100) {
int32_t t2101 = v24839;
bool t2102 = t2101 == ((int32_t)26LL);
t2100 = t2102; }
if (t2100) {
return ((int32_t)7LL);
} else {
}
int32_t t2103 = v24839;
bool t2104 = t2103 == ((int32_t)32LL);
bool t2105 = t2104;
if (t2105) {
int32_t t2106 = v24855;
bool t2107 = t2106 == ((int32_t)34LL);
bool t2108 = t2107;
if (!t2108) {
int32_t t2109 = v24855;
bool t2110 = t2109 == ((int32_t)35LL);
t2108 = t2110; }
t2105 = t2108; }
if (t2105) {
int32_t t2111 = v24847;
bool t2112 = t2111 != ((int32_t)33LL);
if (t2112) {
return ((int32_t)-33LL);
} else {
}
int32_t t2113 = checked_index(((int32_t)2LL), v24863.len, 839);
((int32_t *)v24863.data)[t2113] = ((int32_t)3LL);
int32_t t2114 = v24855;
bool t2115 = t2114 == ((int32_t)34LL);
if (t2115) {
return ((int32_t)11LL);
} else {
}
return ((int32_t)12LL);
} else {
}
int32_t t2116 = v24839;
bool t2117 = t2116 == ((int32_t)36LL);
if (t2117) {
int32_t t2118 = v24847;
bool t2119 = t2118 != ((int32_t)4LL);
if (t2119) {
return ((int32_t)-4LL);
} else {
}
int32_t t2120 = checked_index(((int32_t)2LL), v24863.len, 846);
((int32_t *)v24863.data)[t2120] = ((int32_t)2LL);
return ((int32_t)13LL);
} else {
}
int32_t t2121 = v24839;
bool t2122 = t2121 == ((int32_t)1LL);
bool t2123 = t2122;
if (!t2123) {
int32_t t2124 = v24839;
bool t2125 = t2124 == ((int32_t)2LL);
t2123 = t2125; }
bool t2126 = t2123;
if (!t2126) {
int32_t t2127 = v24839;
bool t2128 = t2127 == ((int32_t)34LL);
t2126 = t2128; }
bool t2129 = t2126;
if (!t2129) {
int32_t t2130 = v24839;
bool t2131 = t2130 == ((int32_t)35LL);
t2129 = t2131; }
bool t2132 = t2129;
if (t2132) {
int32_t t2133 = v24847;
bool t2134 = t2133 == ((int32_t)38LL);
t2132 = t2134; }
if (t2132) {
int32_t t2135 = checked_index(((int32_t)2LL), v24863.len, 849);
((int32_t *)v24863.data)[t2135] = ((int32_t)2LL);
return ((int32_t)14LL);
} else {
}
int32_t t2136 = checked_index(((int32_t)0LL), v24863.len, 851);
((int32_t *)v24863.data)[t2136] = ((int32_t)3LL);
int32_t t2137 = checked_index(((int32_t)2LL), v24863.len, 852);
((int32_t *)v24863.data)[t2137] = ((int32_t)0LL);
return ((int32_t)15LL);
}
int32_t bfcore_match_head(Array v27059, int32_t v27070, Array v27082) {
int32_t v27114 = ((int32_t)0LL);
int32_t t2138 = v27070;
bool t2139 = t2138 != ((int32_t)0LL);
if (t2139) {
int32_t t2140 = v27114;
int32_t t2141 = checked_index(t2140, v27059.len, 862);
int32_t t2142 = ((int32_t *)v27059.data)[t2141];
bool t2143 = t2142 == ((int32_t)9LL);
if (t2143) {
int32_t t2144 = v27114;
int32_t t2145 = add_i32(t2144, ((int32_t)1LL), 863);
v27114 = t2145;
} else {
}
int32_t t2146 = v27114;
int32_t t2147 = checked_index(t2146, v27059.len, 864);
int32_t t2148 = ((int32_t *)v27059.data)[t2147];
bool t2149 = t2148 == ((int32_t)10LL);
if (t2149) {
int32_t t2150 = v27114;
int32_t t2151 = add_i32(t2150, ((int32_t)1LL), 865);
v27114 = t2151;
} else {
}
} else {
}
int32_t t2152 = checked_index(((int32_t)0LL), v27082.len, 866);
int32_t t2153 = v27114;
((int32_t *)v27082.data)[t2152] = t2153;
int32_t t2154 = v27114;
int32_t t2155 = checked_index(t2154, v27059.len, 867);
int32_t t2156 = ((int32_t *)v27059.data)[t2155];
bool t2157 = t2156 == ((int32_t)7LL);
if (t2157) {
int32_t t2158 = checked_index(((int32_t)0LL), v27082.len, 868);
int32_t t2159 = ((int32_t *)v27082.data)[t2158];
((int32_t *)v27082.data)[t2158] = add_i32(t2159, ((int32_t)1LL), 868);
return ((int32_t)0LL);
} else {
}
int32_t t2160 = v27114;
int32_t t2161 = checked_index(t2160, v27059.len, 870);
int32_t t2162 = ((int32_t *)v27059.data)[t2161];
bool t2163 = t2162 != ((int32_t)1LL);
bool t2164 = t2163;
if (t2164) {
int32_t t2165 = v27114;
int32_t t2166 = checked_index(t2165, v27059.len, 870);
int32_t t2167 = ((int32_t *)v27059.data)[t2166];
bool t2168 = t2167 != ((int32_t)2LL);
t2164 = t2168; }
if (t2164) {
return ((int32_t)-1LL);
} else {
}
int32_t t2169 = checked_index(((int32_t)1LL), v27082.len, 872);
int32_t t2170 = v27114;
((int32_t *)v27082.data)[t2169] = t2170;
int32_t t2171 = v27114;
int32_t t2172 = add_i32(t2171, ((int32_t)1LL), 873);
v27114 = t2172;
int32_t t2173 = v27114;
int32_t t2174 = checked_index(t2173, v27059.len, 874);
int32_t t2175 = ((int32_t *)v27059.data)[t2174];
bool t2176 = t2175 != ((int32_t)4LL);
if (t2176) {
int32_t t2177 = checked_index(((int32_t)0LL), v27082.len, 875);
int32_t t2178 = v27114;
((int32_t *)v27082.data)[t2177] = t2178;
return ((int32_t)1LL);
} else {
}
int32_t t2179 = v27114;
int32_t t2180 = add_i32(t2179, ((int32_t)1LL), 877);
v27114 = t2180;
int32_t t2181 = checked_index(((int32_t)0LL), v27082.len, 878);
int32_t t2182 = v27114;
((int32_t *)v27082.data)[t2181] = t2182;
int32_t t2183 = v27114;
int32_t t2184 = checked_index(t2183, v27059.len, 879);
int32_t t2185 = ((int32_t *)v27059.data)[t2184];
bool t2186 = t2185 != ((int32_t)1LL);
bool t2187 = t2186;
if (t2187) {
int32_t t2188 = v27114;
int32_t t2189 = checked_index(t2188, v27059.len, 879);
int32_t t2190 = ((int32_t *)v27059.data)[t2189];
bool t2191 = t2190 != ((int32_t)2LL);
t2187 = t2191; }
if (t2187) {
return ((int32_t)-1LL);
} else {
}
int32_t t2192 = checked_index(((int32_t)2LL), v27082.len, 881);
int32_t t2193 = v27114;
((int32_t *)v27082.data)[t2192] = t2193;
int32_t t2194 = v27114;
int32_t t2195 = add_i32(t2194, ((int32_t)1LL), 882);
v27114 = t2195;
int32_t t2196 = checked_index(((int32_t)0LL), v27082.len, 883);
int32_t t2197 = v27114;
((int32_t *)v27082.data)[t2196] = t2197;
int32_t t2198 = v27114;
int32_t t2199 = checked_index(t2198, v27059.len, 884);
int32_t t2200 = ((int32_t *)v27059.data)[t2199];
bool t2201 = t2200 != ((int32_t)5LL);
if (t2201) {
return ((int32_t)-5LL);
} else {
}
int32_t t2202 = checked_index(((int32_t)0LL), v27082.len, 886);
int32_t t2203 = ((int32_t *)v27082.data)[t2202];
((int32_t *)v27082.data)[t2202] = add_i32(t2203, ((int32_t)1LL), 886);
return ((int32_t)2LL);
}
int32_t bfcore_cycles(Array v27756, Array v27772, Array v27786, Array v27804) {
int32_t t2204 = v27804.len;
int32_t v27836 = t2204;
int32_t v27863 = ((int32_t)0LL);
int32_t v27882 = ((int32_t)0LL);
int32_t v27898 = ((int32_t)0LL);
int32_t t2205 = v27836;
int32_t t2206 = t2205;
for (int32_t v27916 = ((int32_t)0LL); v27916 < t2206; ++v27916) {
int32_t t2207 = v27916;
int32_t t2208 = mul_i32(t2207, ((int32_t)6LL), 897);
int32_t t2209 = checked_index(t2208, v27786.len, 897);
int32_t t2210 = ((int32_t *)v27786.data)[t2209];
bool t2211 = t2210 != ((int32_t)0LL);
if (t2211) {
continue;
} else {
}
int32_t t2212 = checked_index(((int32_t)4LL), v27786.len, 899);
int32_t t2213 = v27916;
((int32_t *)v27786.data)[t2212] = t2213;
v27898 = ((int32_t)1LL);
for (;;) {
int32_t t2214 = v27898;
bool t2215 = t2214 > ((int32_t)0LL);
if (!(t2215)) break;
int32_t t2216 = v27898;
int32_t t2217 = sub_i32(t2216, ((int32_t)1LL), 902);
int32_t t2218 = mul_i32(t2217, ((int32_t)6LL), 902);
int32_t t2219 = add_i32(t2218, ((int32_t)4LL), 902);
int32_t t2220 = checked_index(t2219, v27786.len, 902);
int32_t t2221 = ((int32_t *)v27786.data)[t2220];
int32_t v28061 = t2221;
int32_t t2222 = v28061;
int32_t t2223 = mul_i32(t2222, ((int32_t)6LL), 903);
int32_t v28107 = t2223;
int32_t t2224 = v28107;
int32_t t2225 = checked_index(t2224, v27786.len, 904);
int32_t t2226 = ((int32_t *)v27786.data)[t2225];
bool t2227 = t2226 == ((int32_t)0LL);
if (t2227) {
int32_t t2228 = v27863;
int32_t t2229 = add_i32(t2228, ((int32_t)1LL), 905);
v27863 = t2229;
int32_t t2230 = v28107;
int32_t t2231 = checked_index(t2230, v27786.len, 906);
int32_t t2232 = v27863;
((int32_t *)v27786.data)[t2231] = t2232;
int32_t t2233 = v28107;
int32_t t2234 = add_i32(t2233, ((int32_t)1LL), 907);
int32_t t2235 = checked_index(t2234, v27786.len, 907);
int32_t t2236 = v27863;
((int32_t *)v27786.data)[t2235] = t2236;
int32_t t2237 = v28107;
int32_t t2238 = add_i32(t2237, ((int32_t)2LL), 908);
int32_t t2239 = checked_index(t2238, v27786.len, 908);
int32_t t2240 = v28061;
int32_t t2241 = checked_index(t2240, v27756.len, 908);
int32_t t2242 = ((int32_t *)v27756.data)[t2241];
((int32_t *)v27786.data)[t2239] = t2242;
int32_t t2243 = v28107;
int32_t t2244 = add_i32(t2243, ((int32_t)3LL), 909);
int32_t t2245 = checked_index(t2244, v27786.len, 909);
((int32_t *)v27786.data)[t2245] = ((int32_t)1LL);
int32_t t2246 = v27882;
int32_t t2247 = mul_i32(t2246, ((int32_t)6LL), 910);
int32_t t2248 = add_i32(t2247, ((int32_t)5LL), 910);
int32_t t2249 = checked_index(t2248, v27786.len, 910);
int32_t t2250 = v28061;
((int32_t *)v27786.data)[t2249] = t2250;
int32_t t2251 = v27882;
int32_t t2252 = add_i32(t2251, ((int32_t)1LL), 911);
v27882 = t2252;
} else {
}
int32_t t2253 = v28107;
int32_t t2254 = add_i32(t2253, ((int32_t)2LL), 912);
int32_t t2255 = checked_index(t2254, v27786.len, 912);
int32_t t2256 = ((int32_t *)v27786.data)[t2255];
int32_t v28395 = t2256;
int32_t t2257 = v28395;
int32_t t2258 = v28061;
int32_t t2259 = add_i32(t2258, ((int32_t)1LL), 913);
int32_t t2260 = checked_index(t2259, v27756.len, 913);
int32_t t2261 = ((int32_t *)v27756.data)[t2260];
bool t2262 = t2257 < t2261;
if (t2262) {
int32_t t2263 = v28395;
int32_t t2264 = checked_index(t2263, v27772.len, 914);
int32_t t2265 = ((int32_t *)v27772.data)[t2264];
int32_t v28475 = t2265;
int32_t t2266 = v28475;
int32_t t2267 = mul_i32(t2266, ((int32_t)6LL), 915);
int32_t v28512 = t2267;
int32_t t2268 = v28107;
int32_t t2269 = add_i32(t2268, ((int32_t)2LL), 916);
int32_t t2270 = checked_index(t2269, v27786.len, 916);
int32_t t2271 = ((int32_t *)v27786.data)[t2270];
((int32_t *)v27786.data)[t2270] = add_i32(t2271, ((int32_t)1LL), 916);
int32_t t2272 = v28475;
int32_t t2273 = v28061;
bool t2274 = t2272 == t2273;
if (t2274) {
int32_t t2275 = v28061;
int32_t t2276 = checked_index(t2275, v27804.len, 918);
((int32_t *)v27804.data)[t2276] = ((int32_t)1LL);
} else {
}
int32_t t2277 = v28512;
int32_t t2278 = checked_index(t2277, v27786.len, 919);
int32_t t2279 = ((int32_t *)v27786.data)[t2278];
bool t2280 = t2279 == ((int32_t)0LL);
if (t2280) {
int32_t t2281 = v27898;
int32_t t2282 = mul_i32(t2281, ((int32_t)6LL), 920);
int32_t t2283 = add_i32(t2282, ((int32_t)4LL), 920);
int32_t t2284 = checked_index(t2283, v27786.len, 920);
int32_t t2285 = v28475;
((int32_t *)v27786.data)[t2284] = t2285;
int32_t t2286 = v27898;
int32_t t2287 = add_i32(t2286, ((int32_t)1LL), 921);
v27898 = t2287;
} else {
int32_t t2288 = v28512;
int32_t t2289 = add_i32(t2288, ((int32_t)3LL), 922);
int32_t t2290 = checked_index(t2289, v27786.len, 922);
int32_t t2291 = ((int32_t *)v27786.data)[t2290];
bool t2292 = t2291 != ((int32_t)0LL);
bool t2293 = t2292;
if (t2293) {
int32_t t2294 = v28512;
int32_t t2295 = checked_index(t2294, v27786.len, 922);
int32_t t2296 = ((int32_t *)v27786.data)[t2295];
int32_t t2297 = v28107;
int32_t t2298 = add_i32(t2297, ((int32_t)1LL), 922);
int32_t t2299 = checked_index(t2298, v27786.len, 922);
int32_t t2300 = ((int32_t *)v27786.data)[t2299];
bool t2301 = t2296 < t2300;
t2293 = t2301; }
if (t2293) {
int32_t t2302 = v28107;
int32_t t2303 = add_i32(t2302, ((int32_t)1LL), 923);
int32_t t2304 = checked_index(t2303, v27786.len, 923);
int32_t t2305 = v28512;
int32_t t2306 = checked_index(t2305, v27786.len, 923);
int32_t t2307 = ((int32_t *)v27786.data)[t2306];
((int32_t *)v27786.data)[t2304] = t2307;
} else {
}
}
continue;
} else {
}
int32_t t2308 = v27898;
int32_t t2309 = sub_i32(t2308, ((int32_t)1LL), 925);
v27898 = t2309;
int32_t t2310 = v27898;
bool t2311 = t2310 > ((int32_t)0LL);
if (t2311) {
int32_t t2312 = v27898;
int32_t t2313 = sub_i32(t2312, ((int32_t)1LL), 927);
int32_t t2314 = mul_i32(t2313, ((int32_t)6LL), 927);
int32_t t2315 = add_i32(t2314, ((int32_t)4LL), 927);
int32_t t2316 = checked_index(t2315, v27786.len, 927);
int32_t t2317 = ((int32_t *)v27786.data)[t2316];
int32_t t2318 = mul_i32(t2317, ((int32_t)6LL), 927);
int32_t v28918 = t2318;
int32_t t2319 = v28107;
int32_t t2320 = add_i32(t2319, ((int32_t)1LL), 928);
int32_t t2321 = checked_index(t2320, v27786.len, 928);
int32_t t2322 = ((int32_t *)v27786.data)[t2321];
int32_t t2323 = v28918;
int32_t t2324 = add_i32(t2323, ((int32_t)1LL), 928);
int32_t t2325 = checked_index(t2324, v27786.len, 928);
int32_t t2326 = ((int32_t *)v27786.data)[t2325];
bool t2327 = t2322 < t2326;
if (t2327) {
int32_t t2328 = v28918;
int32_t t2329 = add_i32(t2328, ((int32_t)1LL), 929);
int32_t t2330 = checked_index(t2329, v27786.len, 929);
int32_t t2331 = v28107;
int32_t t2332 = add_i32(t2331, ((int32_t)1LL), 929);
int32_t t2333 = checked_index(t2332, v27786.len, 929);
int32_t t2334 = ((int32_t *)v27786.data)[t2333];
((int32_t *)v27786.data)[t2330] = t2334;
} else {
}
} else {
}
int32_t t2335 = v28107;
int32_t t2336 = add_i32(t2335, ((int32_t)1LL), 930);
int32_t t2337 = checked_index(t2336, v27786.len, 930);
int32_t t2338 = ((int32_t *)v27786.data)[t2337];
int32_t t2339 = v28107;
int32_t t2340 = checked_index(t2339, v27786.len, 930);
int32_t t2341 = ((int32_t *)v27786.data)[t2340];
bool t2342 = t2338 == t2341;
if (t2342) {
int32_t t2343 = v27882;
int32_t t2344 = sub_i32(t2343, ((int32_t)1LL), 931);
int32_t t2345 = mul_i32(t2344, ((int32_t)6LL), 931);
int32_t t2346 = add_i32(t2345, ((int32_t)5LL), 931);
int32_t t2347 = checked_index(t2346, v27786.len, 931);
int32_t t2348 = ((int32_t *)v27786.data)[t2347];
int32_t t2349 = v28061;
bool t2350 = t2348 != t2349;
bool v29118 = t2350;
for (;;) {
int32_t t2351 = v27882;
bool t2352 = t2351 > ((int32_t)0LL);
if (!(t2352)) break;
int32_t t2353 = v27882;
int32_t t2354 = sub_i32(t2353, ((int32_t)1LL), 933);
v27882 = t2354;
int32_t t2355 = v27882;
int32_t t2356 = mul_i32(t2355, ((int32_t)6LL), 934);
int32_t t2357 = add_i32(t2356, ((int32_t)5LL), 934);
int32_t t2358 = checked_index(t2357, v27786.len, 934);
int32_t t2359 = ((int32_t *)v27786.data)[t2358];
int32_t v29239 = t2359;
int32_t t2360 = v29239;
int32_t t2361 = mul_i32(t2360, ((int32_t)6LL), 935);
int32_t t2362 = add_i32(t2361, ((int32_t)3LL), 935);
int32_t t2363 = checked_index(t2362, v27786.len, 935);
((int32_t *)v27786.data)[t2363] = ((int32_t)0LL);
bool t2364 = v29118;
if (t2364) {
int32_t t2365 = v29239;
int32_t t2366 = checked_index(t2365, v27804.len, 937);
((int32_t *)v27804.data)[t2366] = ((int32_t)1LL);
} else {
}
int32_t t2367 = v29239;
int32_t t2368 = v28061;
bool t2369 = t2367 == t2368;
if (t2369) {
break;
} else {
}
}
} else {
}
}
}
int32_t t2370 = v27863;
return t2370;
}
