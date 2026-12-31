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
int32_t bfcore_match_head(Array v29036, int32_t v29047, Array v29059);
int32_t bfcore_cycles(Array v29733, Array v29749, Array v29763, Array v29781);
int32_t bfcore_ast_links(Array v31605, Array v31619, Array v31637);
int32_t bfcore_push_slot(Array v32249, int32_t v32268, int32_t v32283);
int32_t bfcore_scope_step(Array v32646, Array v32665, int32_t v32683, int32_t v32692, int32_t v32705);
int32_t bfcore_ast_build(Array v33308, Array v33324);
int32_t bfcore_module_visit(Array v34095, Array v34115, int32_t v34137, int32_t v34148, int32_t v34159);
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
{
int32_t t45 = v513;
int32_t t46 = bf_text_octet(v447, t45, 18);
int32_t t47 = v469;
bool t48 = bfcore_digit(t46, t47);
if (t48) {
v494 = true;
goto bf_join_44; } }
{
int32_t t49 = v513;
int32_t t50 = bf_text_octet(v447, t49, 20);
bool t51 = t50 == ((int32_t)95LL);
bool t52 = t51;
if (t52) {
bool t53 = v494;
t52 = t53; }
if (t52) {
v494 = false;
goto bf_join_44; } }
{
break;
} bf_join_44: ;
int32_t t54 = v513;
int32_t t55 = add_i32(t54, ((int32_t)1LL), 24);
v513 = t55;
}
bool t56 = v494;
bool t57 = !(t56);
if (t57) {
int32_t t58 = v513;
int32_t t59 = sub_i32(0, t58, 26);
int32_t t60 = sub_i32(t59, ((int32_t)1LL), 26);
return t60;
} else {
}
int32_t t61 = v513;
return t61;
}
static bool bfcore_pair(int32_t v772, int32_t v780) {
int32_t t62 = v772;
int32_t t63 = v780;
bool t64 = t62 == t63;
if (t64) {
int32_t t65 = v772;
bool t66 = t65 == ((int32_t)58LL);
bool t67 = t66;
if (!t67) {
int32_t t68 = v772;
bool t69 = t68 == ((int32_t)60LL);
t67 = t69; }
bool t70 = t67;
if (!t70) {
int32_t t71 = v772;
bool t72 = t71 == ((int32_t)46LL);
t70 = t72; }
bool t73 = t70;
if (!t73) {
int32_t t74 = v772;
bool t75 = t74 == ((int32_t)61LL);
t73 = t75; }
bool t76 = t73;
if (!t76) {
int32_t t77 = v772;
bool t78 = t77 == ((int32_t)38LL);
t76 = t78; }
bool t79 = t76;
if (!t79) {
int32_t t80 = v772;
bool t81 = t80 == ((int32_t)124LL);
t79 = t81; }
return t79;
} else {
}
int32_t t82 = v780;
bool t83 = t82 == ((int32_t)61LL);
bool t84 = t83;
if (t84) {
int32_t t85 = v772;
bool t86 = t85 == ((int32_t)33LL);
bool t87 = t86;
if (!t87) {
int32_t t88 = v772;
bool t89 = t88 == ((int32_t)60LL);
t87 = t89; }
bool t90 = t87;
if (!t90) {
int32_t t91 = v772;
bool t92 = t91 == ((int32_t)62LL);
t90 = t92; }
bool t93 = t90;
if (!t93) {
int32_t t94 = v772;
bool t95 = t94 == ((int32_t)43LL);
t93 = t95; }
bool t96 = t93;
if (!t96) {
int32_t t97 = v772;
bool t98 = t97 == ((int32_t)45LL);
t96 = t98; }
bool t99 = t96;
if (!t99) {
int32_t t100 = v772;
bool t101 = t100 == ((int32_t)42LL);
t99 = t101; }
bool t102 = t99;
if (!t102) {
int32_t t103 = v772;
bool t104 = t103 == ((int32_t)47LL);
t102 = t104; }
bool t105 = t102;
if (!t105) {
int32_t t106 = v772;
bool t107 = t106 == ((int32_t)37LL);
t105 = t107; }
t84 = t105; }
return t84;
}
static int32_t bfcore_hex4(Array v1073, int32_t v1083, int32_t v1093) {
int32_t t108 = v1093;
int32_t t109 = v1083;
int32_t t110 = sub_i32(t108, t109, 36);
bool t111 = t110 < ((int32_t)4LL);
if (t111) {
return ((int32_t)-1LL);
} else {
}
int32_t v1154 = ((int32_t)0LL);
int32_t t112 = ((int32_t)4LL);
for (int32_t v1168 = ((int32_t)0LL); v1168 < t112; ++v1168) {
int32_t t113 = v1083;
int32_t t114 = v1168;
int32_t t115 = add_i32(t113, t114, 40);
int32_t v1191 = t115;
int32_t t116 = v1191;
int32_t t117 = bf_text_octet(v1073, t116, 41);
int32_t v1215 = t117;
{
int32_t t119 = v1215;
bool t120 = bfcore_decimal(t119);
if (t120) {
int32_t t121 = v1154;
int32_t t122 = mul_i32(t121, ((int32_t)16LL), 43);
int32_t t123 = v1215;
int32_t t124 = add_i32(t122, t123, 43);
int32_t t125 = sub_i32(t124, ((int32_t)48LL), 43);
v1154 = t125;
goto bf_join_118; } }
{
int32_t t126 = v1215;
bool t127 = t126 >= ((int32_t)65LL);
bool t128 = t127;
if (t128) {
int32_t t129 = v1215;
bool t130 = t129 <= ((int32_t)70LL);
t128 = t130; }
if (t128) {
int32_t t131 = v1154;
int32_t t132 = mul_i32(t131, ((int32_t)16LL), 45);
int32_t t133 = v1215;
int32_t t134 = add_i32(t132, t133, 45);
int32_t t135 = sub_i32(t134, ((int32_t)55LL), 45);
v1154 = t135;
goto bf_join_118; } }
{
int32_t t136 = v1215;
bool t137 = t136 >= ((int32_t)97LL);
bool t138 = t137;
if (t138) {
int32_t t139 = v1215;
bool t140 = t139 <= ((int32_t)102LL);
t138 = t140; }
if (t138) {
int32_t t141 = v1154;
int32_t t142 = mul_i32(t141, ((int32_t)16LL), 47);
int32_t t143 = v1215;
int32_t t144 = add_i32(t142, t143, 47);
int32_t t145 = sub_i32(t144, ((int32_t)87LL), 47);
v1154 = t145;
goto bf_join_118; } }
{
return ((int32_t)-1LL);
} bf_join_118: ;
}
int32_t t146 = v1154;
return t146;
}
static int32_t bfcore_validate_literal(Array v1484, int32_t v1494, int32_t v1504) {
int32_t t147 = v1494;
int32_t v1528 = t147;
int32_t v1544 = ((int32_t)0LL);
for (;;) {
int32_t t148 = v1528;
int32_t t149 = v1504;
bool t150 = t148 < t149;
if (!(t150)) break;
int32_t t151 = v1528;
int32_t t152 = bf_text_octet(v1484, t151, 56);
int32_t v1586 = t152;
int32_t t153 = v1528;
int32_t t154 = add_i32(t153, ((int32_t)1LL), 57);
v1528 = t154;
int32_t t155 = v1586;
bool t156 = t155 == ((int32_t)0LL);
if (t156) {
v1544 = ((int32_t)-7LL);
continue;
} else {
}
int32_t t157 = v1586;
bool t158 = t157 < ((int32_t)32LL);
if (t158) {
return ((int32_t)-6LL);
} else {
}
int32_t t159 = v1586;
bool t160 = t159 != ((int32_t)92LL);
if (t160) {
continue;
} else {
}
int32_t t161 = v1528;
int32_t t162 = v1504;
bool t163 = t161 == t162;
if (t163) {
return ((int32_t)-6LL);
} else {
}
int32_t t164 = v1528;
int32_t t165 = bf_text_octet(v1484, t164, 67);
int32_t v1807 = t165;
int32_t t166 = v1528;
int32_t t167 = add_i32(t166, ((int32_t)1LL), 68);
v1528 = t167;
{
int32_t t169 = v1807;
bool t170 = t169 == ((int32_t)117LL);
if (t170) {
int32_t t171 = v1528;
int32_t t172 = v1504;
int32_t t173 = bfcore_hex4(v1484, t171, t172);
int32_t v1878 = t173;
int32_t t174 = v1528;
int32_t t175 = add_i32(t174, ((int32_t)4LL), 71);
v1528 = t175;
int32_t t176 = v1878;
bool t177 = t176 < ((int32_t)0LL);
bool t178 = t177;
if (!t178) {
int32_t t179 = v1878;
bool t180 = t179 >= ((int32_t)56320LL);
bool t181 = t180;
if (t181) {
int32_t t182 = v1878;
bool t183 = t182 <= ((int32_t)57343LL);
t181 = t183; }
t178 = t181; }
if (t178) {
return ((int32_t)-6LL);
} else {
}
int32_t t184 = v1878;
bool t185 = t184 == ((int32_t)0LL);
if (t185) {
v1544 = ((int32_t)-7LL);
} else {
}
int32_t t186 = v1878;
bool t187 = t186 >= ((int32_t)55296LL);
bool t188 = t187;
if (t188) {
int32_t t189 = v1878;
bool t190 = t189 <= ((int32_t)56319LL);
t188 = t190; }
if (t188) {
int32_t t191 = v1504;
int32_t t192 = v1528;
int32_t t193 = sub_i32(t191, t192, 77);
bool t194 = t193 < ((int32_t)6LL);
bool t195 = t194;
if (!t195) {
int32_t t196 = v1528;
int32_t t197 = bf_text_octet(v1484, t196, 77);
bool t198 = t197 != ((int32_t)92LL);
t195 = t198; }
bool t199 = t195;
if (!t199) {
int32_t t200 = v1528;
int32_t t201 = add_i32(t200, ((int32_t)1LL), 77);
int32_t t202 = bf_text_octet(v1484, t201, 77);
bool t203 = t202 != ((int32_t)117LL);
t199 = t203; }
if (t199) {
return ((int32_t)-6LL);
} else {
}
int32_t t204 = v1528;
int32_t t205 = add_i32(t204, ((int32_t)2LL), 79);
int32_t t206 = v1504;
int32_t t207 = bfcore_hex4(v1484, t205, t206);
int32_t v2237 = t207;
int32_t t208 = v2237;
bool t209 = t208 < ((int32_t)56320LL);
bool t210 = t209;
if (!t210) {
int32_t t211 = v2237;
bool t212 = t211 > ((int32_t)57343LL);
t210 = t212; }
if (t210) {
return ((int32_t)-6LL);
} else {
}
int32_t t213 = v1528;
int32_t t214 = add_i32(t213, ((int32_t)6LL), 82);
v1528 = t214;
} else {
}
goto bf_join_168; } }
{
int32_t t215 = v1807;
bool t216 = t215 == ((int32_t)34LL);
bool t217 = t216;
if (!t217) {
int32_t t218 = v1807;
bool t219 = t218 == ((int32_t)47LL);
t217 = t219; }
bool t220 = t217;
if (!t220) {
int32_t t221 = v1807;
bool t222 = t221 == ((int32_t)92LL);
t220 = t222; }
bool t223 = t220;
if (!t223) {
int32_t t224 = v1807;
bool t225 = t224 == ((int32_t)98LL);
t223 = t225; }
bool t226 = t223;
if (!t226) {
int32_t t227 = v1807;
bool t228 = t227 == ((int32_t)102LL);
t226 = t228; }
bool t229 = t226;
if (!t229) {
int32_t t230 = v1807;
bool t231 = t230 == ((int32_t)110LL);
t229 = t231; }
bool t232 = t229;
if (!t232) {
int32_t t233 = v1807;
bool t234 = t233 == ((int32_t)114LL);
t232 = t234; }
bool t235 = t232;
if (!t235) {
int32_t t236 = v1807;
bool t237 = t236 == ((int32_t)116LL);
t235 = t237; }
bool t238 = !(t235);
if (t238) {
return ((int32_t)-6LL);
goto bf_join_168; } }
{
} bf_join_168: ;
}
int32_t t239 = v1544;
return t239;
}
int32_t bfcore_scan(Array v2512, Array v2522) {
int32_t t240 = bf_text_length(v2512, 88);
int32_t v2553 = t240;
int32_t v2578 = ((int32_t)0LL);
int32_t v2592 = ((int32_t)0LL);
for (;;) {
int32_t t241 = v2578;
int32_t t242 = v2553;
bool t243 = t241 < t242;
if (!(t243)) break;
int32_t t244 = v2578;
int32_t v2627 = t244;
int32_t t245 = v2578;
int32_t t246 = bf_text_octet(v2512, t245, 93);
int32_t v2649 = t246;
int32_t t247 = v2578;
int32_t t248 = add_i32(t247, ((int32_t)1LL), 94);
v2578 = t248;
int32_t v2695 = ((int32_t)-1LL);
int32_t t249 = v2578;
int32_t t250 = v2553;
bool t251 = t249 < t250;
if (t251) {
int32_t t252 = v2578;
int32_t t253 = bf_text_octet(v2512, t252, 97);
v2695 = t253;
} else {
}
int32_t t254 = v2649;
bool t255 = t254 == ((int32_t)32LL);
bool t256 = t255;
if (!t256) {
int32_t t257 = v2649;
bool t258 = t257 == ((int32_t)9LL);
t256 = t258; }
bool t259 = t256;
if (!t259) {
int32_t t260 = v2649;
bool t261 = t260 == ((int32_t)10LL);
t259 = t261; }
bool t262 = t259;
if (!t262) {
int32_t t263 = v2649;
bool t264 = t263 == ((int32_t)12LL);
t262 = t264; }
bool t265 = t262;
if (!t265) {
int32_t t266 = v2649;
bool t267 = t266 == ((int32_t)13LL);
t265 = t267; }
if (t265) {
continue;
} else {
}
int32_t t268 = v2649;
bool t269 = t268 == ((int32_t)47LL);
bool t270 = t269;
if (t270) {
int32_t t271 = v2695;
bool t272 = t271 == ((int32_t)47LL);
t270 = t272; }
if (t270) {
for (;;) {
int32_t t273 = v2578;
int32_t t274 = v2553;
bool t275 = t273 < t274;
bool t276 = t275;
if (t276) {
int32_t t277 = v2578;
int32_t t278 = bf_text_octet(v2512, t277, 101);
bool t279 = t278 != ((int32_t)10LL);
t276 = t279; }
if (!(t276)) break;
int32_t t280 = v2578;
int32_t t281 = add_i32(t280, ((int32_t)1LL), 102);
v2578 = t281;
}
continue;
} else {
}
int32_t t282 = v2649;
bool t283 = t282 == ((int32_t)47LL);
bool t284 = t283;
if (t284) {
int32_t t285 = v2695;
bool t286 = t285 == ((int32_t)42LL);
t284 = t286; }
if (t284) {
int32_t t287 = v2578;
int32_t t288 = add_i32(t287, ((int32_t)1LL), 105);
v2578 = t288;
for (;;) {
int32_t t289 = v2578;
int32_t t290 = add_i32(t289, ((int32_t)1LL), 106);
int32_t t291 = v2553;
bool t292 = t290 < t291;
bool t293 = t292;
if (t293) {
int32_t t294 = v2578;
int32_t t295 = bf_text_octet(v2512, t294, 106);
bool t296 = t295 == ((int32_t)42LL);
bool t297 = t296;
if (t297) {
int32_t t298 = v2578;
int32_t t299 = add_i32(t298, ((int32_t)1LL), 106);
int32_t t300 = bf_text_octet(v2512, t299, 106);
bool t301 = t300 == ((int32_t)47LL);
t297 = t301; }
bool t302 = !(t297);
t293 = t302; }
if (!(t293)) break;
int32_t t303 = v2578;
int32_t t304 = add_i32(t303, ((int32_t)1LL), 107);
v2578 = t304;
}
int32_t t305 = v2578;
int32_t t306 = add_i32(t305, ((int32_t)1LL), 108);
int32_t t307 = v2553;
bool t308 = t306 >= t307;
if (t308) {
int32_t t309 = checked_index(((int32_t)0LL), v2522.len, 109);
int32_t t310 = v2627;
((int32_t *)v2522.data)[t309] = t310;
return ((int32_t)-1LL);
} else {
}
int32_t t311 = v2578;
int32_t t312 = add_i32(t311, ((int32_t)2LL), 111);
v2578 = t312;
continue;
} else {
}
{
int32_t t314 = v2649;
bool t315 = bfcore_letter(t314);
if (t315) {
for (;;) {
int32_t t316 = v2578;
int32_t t317 = v2553;
bool t318 = t316 < t317;
bool t319 = t318;
if (t319) {
int32_t t320 = v2578;
int32_t t321 = bf_text_octet(v2512, t320, 114);
bool t322 = bfcore_letter(t321);
bool t323 = t322;
if (!t323) {
int32_t t324 = v2578;
int32_t t325 = bf_text_octet(v2512, t324, 114);
bool t326 = bfcore_decimal(t325);
t323 = t326; }
t319 = t323; }
if (!(t319)) break;
int32_t t327 = v2578;
int32_t t328 = add_i32(t327, ((int32_t)1LL), 115);
v2578 = t328;
}
goto bf_join_313; } }
{
int32_t t329 = v2649;
bool t330 = bfcore_decimal(t329);
if (t330) {
int32_t v3403 = ((int32_t)10LL);
int32_t t331 = v2649;
bool t332 = t331 == ((int32_t)48LL);
if (t332) {
{
int32_t t334 = v2695;
bool t335 = t334 == ((int32_t)120LL);
if (t335) {
v3403 = ((int32_t)16LL);
goto bf_join_333; } }
{
int32_t t336 = v2695;
bool t337 = t336 == ((int32_t)98LL);
if (t337) {
v3403 = ((int32_t)2LL);
goto bf_join_333; } }
{
int32_t t338 = v2695;
bool t339 = t338 == ((int32_t)111LL);
if (t339) {
v3403 = ((int32_t)8LL);
goto bf_join_333; } }
{
} bf_join_333: ;
} else {
}
int32_t t340 = v3403;
bool t341 = t340 != ((int32_t)10LL);
if (t341) {
int32_t t342 = v2578;
int32_t t343 = add_i32(t342, ((int32_t)1LL), 126);
int32_t t344 = v3403;
int32_t t345 = bfcore_digits(v2512, t343, t344);
v2578 = t345;
int32_t t346 = v2578;
bool t347 = t346 >= ((int32_t)0LL);
bool t348 = t347;
if (t348) {
int32_t t349 = v2578;
int32_t t350 = v2553;
bool t351 = t349 < t350;
t348 = t351; }
bool t352 = t348;
if (t352) {
int32_t t353 = v2578;
int32_t t354 = bf_text_octet(v2512, t353, 127);
bool t355 = bfcore_decimal(t354);
bool t356 = t355;
if (!t356) {
int32_t t357 = v2578;
int32_t t358 = bf_text_octet(v2512, t357, 127);
bool t359 = bfcore_letter(t358);
bool t360 = t359;
if (t360) {
int32_t t361 = v2578;
int32_t t362 = bf_text_octet(v2512, t361, 127);
bool t363 = t362 != ((int32_t)95LL);
t360 = t363; }
t356 = t360; }
t352 = t356; }
if (t352) {
int32_t t364 = checked_index(((int32_t)0LL), v2522.len, 128);
int32_t t365 = v2578;
((int32_t *)v2522.data)[t364] = t365;
return ((int32_t)-2LL);
} else {
}
} else {
int32_t t366 = v2627;
int32_t t367 = bfcore_digits(v2512, t366, ((int32_t)10LL));
v2578 = t367;
int32_t t368 = v2578;
bool t369 = t368 >= ((int32_t)0LL);
bool t370 = t369;
if (t370) {
int32_t t371 = v2578;
int32_t t372 = add_i32(t371, ((int32_t)1LL), 132);
int32_t t373 = v2553;
bool t374 = t372 < t373;
t370 = t374; }
bool t375 = t370;
if (t375) {
int32_t t376 = v2578;
int32_t t377 = bf_text_octet(v2512, t376, 132);
bool t378 = t377 == ((int32_t)46LL);
t375 = t378; }
bool t379 = t375;
if (t379) {
int32_t t380 = v2578;
int32_t t381 = add_i32(t380, ((int32_t)1LL), 132);
int32_t t382 = bf_text_octet(v2512, t381, 132);
bool t383 = bfcore_decimal(t382);
t379 = t383; }
if (t379) {
int32_t t384 = v2578;
int32_t t385 = add_i32(t384, ((int32_t)1LL), 133);
int32_t t386 = bfcore_digits(v2512, t385, ((int32_t)10LL));
v2578 = t386;
} else {
}
int32_t t387 = v2578;
bool t388 = t387 >= ((int32_t)0LL);
bool t389 = t388;
if (t389) {
int32_t t390 = v2578;
int32_t t391 = v2553;
bool t392 = t390 < t391;
t389 = t392; }
bool t393 = t389;
if (t393) {
int32_t t394 = v2578;
int32_t t395 = bf_text_octet(v2512, t394, 134);
bool t396 = t395 == ((int32_t)69LL);
bool t397 = t396;
if (!t397) {
int32_t t398 = v2578;
int32_t t399 = bf_text_octet(v2512, t398, 134);
bool t400 = t399 == ((int32_t)101LL);
t397 = t400; }
t393 = t397; }
if (t393) {
int32_t t401 = v2578;
int32_t t402 = add_i32(t401, ((int32_t)1LL), 135);
v2578 = t402;
int32_t t403 = v2578;
int32_t t404 = v2553;
bool t405 = t403 < t404;
bool t406 = t405;
if (t406) {
int32_t t407 = v2578;
int32_t t408 = bf_text_octet(v2512, t407, 136);
bool t409 = t408 == ((int32_t)43LL);
bool t410 = t409;
if (!t410) {
int32_t t411 = v2578;
int32_t t412 = bf_text_octet(v2512, t411, 136);
bool t413 = t412 == ((int32_t)45LL);
t410 = t413; }
t406 = t410; }
if (t406) {
int32_t t414 = v2578;
int32_t t415 = add_i32(t414, ((int32_t)1LL), 137);
v2578 = t415;
} else {
}
int32_t t416 = v2578;
int32_t t417 = bfcore_digits(v2512, t416, ((int32_t)10LL));
v2578 = t417;
} else {
}
}
int32_t t418 = v2578;
bool t419 = t418 < ((int32_t)0LL);
if (t419) {
int32_t t420 = checked_index(((int32_t)0LL), v2522.len, 140);
int32_t t421 = v2578;
int32_t t422 = sub_i32(0, t421, 140);
int32_t t423 = sub_i32(t422, ((int32_t)1LL), 140);
((int32_t *)v2522.data)[t420] = t423;
return ((int32_t)-3LL);
} else {
}
goto bf_join_313; } }
{
int32_t t424 = v2649;
bool t425 = t424 == ((int32_t)34LL);
if (t425) {
bool v4449 = false;
bool v4481 = false;
for (;;) {
if (!(true)) break;
int32_t t426 = v2578;
int32_t t427 = v2553;
bool t428 = t426 >= t427;
bool t429 = t428;
if (!t429) {
int32_t t430 = v2578;
int32_t t431 = bf_text_octet(v2512, t430, 146);
bool t432 = t431 == ((int32_t)10LL);
t429 = t432; }
bool t433 = t429;
if (!t433) {
int32_t t434 = v2578;
int32_t t435 = bf_text_octet(v2512, t434, 146);
bool t436 = t435 == ((int32_t)13LL);
t433 = t436; }
if (t433) {
int32_t t437 = checked_index(((int32_t)0LL), v2522.len, 147);
int32_t t438 = v2627;
((int32_t *)v2522.data)[t437] = t438;
return ((int32_t)-4LL);
} else {
}
int32_t t439 = v2578;
int32_t t440 = bf_text_octet(v2512, t439, 149);
int32_t v4672 = t440;
int32_t t441 = v2578;
int32_t t442 = add_i32(t441, ((int32_t)1LL), 150);
v2578 = t442;
bool t443 = v4449;
bool t444 = !(t443);
bool t445 = t444;
if (t445) {
int32_t t446 = v4672;
bool t447 = t446 == ((int32_t)34LL);
t445 = t447; }
if (t445) {
break;
} else {
}
int32_t t448 = v4672;
bool t449 = t448 == ((int32_t)92LL);
bool t450 = t449;
if (!t450) {
int32_t t451 = v4672;
bool t452 = t451 < ((int32_t)32LL);
t450 = t452; }
if (t450) {
v4481 = true;
} else {
}
bool t453 = v4449;
bool t454 = !(t453);
bool t455 = t454;
if (t455) {
int32_t t456 = v4672;
bool t457 = t456 == ((int32_t)92LL);
t455 = t457; }
v4449 = t455;
}
bool t458 = v4481;
if (t458) {
int32_t t459 = v2627;
int32_t t460 = add_i32(t459, ((int32_t)1LL), 157);
int32_t t461 = v2578;
int32_t t462 = sub_i32(t461, ((int32_t)1LL), 157);
int32_t t463 = bfcore_validate_literal(v2512, t460, t462);
int32_t v4946 = t463;
int32_t t464 = v4946;
bool t465 = t464 < ((int32_t)0LL);
if (t465) {
int32_t t466 = checked_index(((int32_t)0LL), v2522.len, 159);
int32_t t467 = v2627;
((int32_t *)v2522.data)[t466] = t467;
int32_t t468 = checked_index(((int32_t)1LL), v2522.len, 160);
int32_t t469 = v2578;
((int32_t *)v2522.data)[t468] = t469;
int32_t t470 = v4946;
return t470;
} else {
}
} else {
}
goto bf_join_313; } }
{
int32_t t471 = v2649;
int32_t t472 = v2695;
bool t473 = bfcore_pair(t471, t472);
if (t473) {
int32_t t474 = v2578;
int32_t t475 = add_i32(t474, ((int32_t)1LL), 163);
v2578 = t475;
int32_t t476 = v2649;
bool t477 = t476 == ((int32_t)46LL);
bool t478 = t477;
if (t478) {
int32_t t479 = v2578;
int32_t t480 = v2553;
bool t481 = t479 < t480;
t478 = t481; }
bool t482 = t478;
if (t482) {
int32_t t483 = v2578;
int32_t t484 = bf_text_octet(v2512, t483, 164);
bool t485 = t484 == ((int32_t)61LL);
t482 = t485; }
if (t482) {
int32_t t486 = v2578;
int32_t t487 = add_i32(t486, ((int32_t)1LL), 165);
v2578 = t487;
} else {
}
goto bf_join_313; } }
{
int32_t t488 = v2649;
bool t489 = t488 == ((int32_t)64LL);
bool t490 = t489;
if (!t490) {
int32_t t491 = v2649;
bool t492 = t491 == ((int32_t)38LL);
t490 = t492; }
bool t493 = t490;
if (!t493) {
int32_t t494 = v2649;
bool t495 = t494 == ((int32_t)40LL);
t493 = t495; }
bool t496 = t493;
if (!t496) {
int32_t t497 = v2649;
bool t498 = t497 == ((int32_t)41LL);
t496 = t498; }
bool t499 = t496;
if (!t499) {
int32_t t500 = v2649;
bool t501 = t500 == ((int32_t)91LL);
t499 = t501; }
bool t502 = t499;
if (!t502) {
int32_t t503 = v2649;
bool t504 = t503 == ((int32_t)93LL);
t502 = t504; }
bool t505 = t502;
if (!t505) {
int32_t t506 = v2649;
bool t507 = t506 == ((int32_t)123LL);
t505 = t507; }
bool t508 = t505;
if (!t508) {
int32_t t509 = v2649;
bool t510 = t509 == ((int32_t)125LL);
t508 = t510; }
bool t511 = t508;
if (!t511) {
int32_t t512 = v2649;
bool t513 = t512 == ((int32_t)43LL);
t511 = t513; }
bool t514 = t511;
if (!t514) {
int32_t t515 = v2649;
bool t516 = t515 == ((int32_t)45LL);
t514 = t516; }
bool t517 = t514;
if (!t517) {
int32_t t518 = v2649;
bool t519 = t518 == ((int32_t)42LL);
t517 = t519; }
bool t520 = t517;
if (!t520) {
int32_t t521 = v2649;
bool t522 = t521 == ((int32_t)47LL);
t520 = t522; }
bool t523 = t520;
if (!t523) {
int32_t t524 = v2649;
bool t525 = t524 == ((int32_t)37LL);
t523 = t525; }
bool t526 = t523;
if (!t526) {
int32_t t527 = v2649;
bool t528 = t527 == ((int32_t)60LL);
t526 = t528; }
bool t529 = t526;
if (!t529) {
int32_t t530 = v2649;
bool t531 = t530 == ((int32_t)62LL);
t529 = t531; }
bool t532 = t529;
if (!t532) {
int32_t t533 = v2649;
bool t534 = t533 == ((int32_t)61LL);
t532 = t534; }
bool t535 = t532;
if (!t535) {
int32_t t536 = v2649;
bool t537 = t536 == ((int32_t)33LL);
t535 = t537; }
bool t538 = t535;
if (!t538) {
int32_t t539 = v2649;
bool t540 = t539 == ((int32_t)44LL);
t538 = t540; }
bool t541 = t538;
if (!t541) {
int32_t t542 = v2649;
bool t543 = t542 == ((int32_t)58LL);
t541 = t543; }
bool t544 = t541;
if (!t544) {
int32_t t545 = v2649;
bool t546 = t545 == ((int32_t)59LL);
t544 = t546; }
bool t547 = t544;
if (!t547) {
int32_t t548 = v2649;
bool t549 = t548 == ((int32_t)46LL);
t547 = t549; }
bool t550 = !(t547);
if (t550) {
int32_t t551 = checked_index(((int32_t)0LL), v2522.len, 167);
int32_t t552 = v2627;
((int32_t *)v2522.data)[t551] = t552;
return ((int32_t)-5LL);
goto bf_join_313; } }
{
} bf_join_313: ;
int32_t t553 = v2592;
int32_t t554 = checked_index(t553, v2522.len, 169);
int32_t t555 = v2627;
((int32_t *)v2522.data)[t554] = t555;
int32_t t556 = v2592;
int32_t t557 = add_i32(t556, ((int32_t)1LL), 170);
int32_t t558 = checked_index(t557, v2522.len, 170);
int32_t t559 = v2578;
((int32_t *)v2522.data)[t558] = t559;
int32_t t560 = v2592;
int32_t t561 = add_i32(t560, ((int32_t)2LL), 171);
v2592 = t561;
}
int32_t t562 = v2592;
return t562;
}
int32_t bfcore_token_info(Array v5743, Array v5753, Array v5768) {
int32_t v5800 = ((int32_t)0LL);
int32_t v5816 = ((int32_t)0LL);
int32_t t563 = v5768.len;
int32_t t564 = div_i32(t563, ((int32_t)2LL), 179);
int32_t t565 = t564;
for (int32_t v5835 = ((int32_t)0LL); v5835 < t565; ++v5835) {
int32_t t566 = v5835;
int32_t t567 = mul_i32(t566, ((int32_t)2LL), 180);
int32_t v5875 = t567;
int32_t v5897 = ((int32_t)0LL);
int32_t t568 = bf_text_length(v5743, 182);
int32_t v5918 = t568;
int32_t t569 = v5875;
int32_t t570 = v5753.len;
bool t571 = t569 < t570;
if (t571) {
int32_t t572 = v5875;
int32_t t573 = checked_index(t572, v5753.len, 184);
int32_t t574 = ((int32_t *)v5753.data)[t573];
v5918 = t574;
v5897 = ((int32_t)7LL);
int32_t t575 = v5875;
int32_t t576 = add_i32(t575, ((int32_t)1LL), 186);
int32_t t577 = checked_index(t576, v5753.len, 186);
int32_t t578 = ((int32_t *)v5753.data)[t577];
int32_t t579 = v5918;
int32_t t580 = add_i32(t579, ((int32_t)1LL), 186);
bool t581 = t578 == t580;
if (t581) {
int32_t t582 = v5918;
int32_t t583 = bf_text_octet(v5743, t582, 187);
int32_t v6077 = t583;
{
int32_t t585 = v6077;
bool t586 = t585 == ((int32_t)58LL);
if (t586) {
v5897 = ((int32_t)1LL);
int32_t t587 = v5816;
int32_t t588 = add_i32(t587, ((int32_t)1LL), 190);
v5816 = t588;
goto bf_join_584; } }
{
int32_t t589 = v6077;
bool t590 = t589 == ((int32_t)123LL);
if (t590) {
v5897 = ((int32_t)2LL);
goto bf_join_584; } }
{
int32_t t591 = v6077;
bool t592 = t591 == ((int32_t)125LL);
if (t592) {
v5897 = ((int32_t)3LL);
goto bf_join_584; } }
{
int32_t t593 = v6077;
bool t594 = t593 == ((int32_t)59LL);
if (t594) {
v5897 = ((int32_t)4LL);
goto bf_join_584; } }
{
int32_t t595 = v6077;
bool t596 = t595 == ((int32_t)40LL);
bool t597 = t596;
if (!t597) {
int32_t t598 = v6077;
bool t599 = t598 == ((int32_t)91LL);
t597 = t599; }
if (t597) {
v5897 = ((int32_t)5LL);
goto bf_join_584; } }
{
int32_t t600 = v6077;
bool t601 = t600 == ((int32_t)41LL);
bool t602 = t601;
if (!t602) {
int32_t t603 = v6077;
bool t604 = t603 == ((int32_t)93LL);
t602 = t604; }
if (t602) {
v5897 = ((int32_t)6LL);
goto bf_join_584; } }
{
} bf_join_584: ;
} else {
}
} else {
}
int32_t v6518 = ((int32_t)-1LL);
int32_t t605 = v5800;
bool t606 = t605 == ((int32_t)0LL);
if (t606) {
v6518 = ((int32_t)0LL);
} else {
}
int32_t t607 = v5918;
int32_t v6584 = t607;
for (;;) {
int32_t t608 = v6584;
int32_t t609 = v5800;
bool t610 = t608 > t609;
if (!(t610)) break;
int32_t t611 = v6584;
int32_t t612 = sub_i32(t611, ((int32_t)1LL), 206);
v6584 = t612;
int32_t t613 = v6584;
int32_t t614 = bf_text_octet(v5743, t613, 207);
bool t615 = t614 == ((int32_t)10LL);
if (t615) {
int32_t t616 = v6584;
int32_t t617 = add_i32(t616, ((int32_t)1LL), 208);
v6518 = t617;
break;
} else {
}
}
int32_t v6733 = ((int32_t)-1LL);
int32_t t618 = v6518;
bool t619 = t618 >= ((int32_t)0LL);
if (t619) {
v6733 = ((int32_t)0LL);
for (;;) {
int32_t t620 = v6518;
int32_t t621 = v5918;
bool t622 = t620 < t621;
if (!(t622)) break;
int32_t t623 = v6518;
int32_t t624 = bf_text_octet(v5743, t623, 214);
int32_t v6840 = t624;
{
int32_t t626 = v6840;
bool t627 = t626 == ((int32_t)32LL);
if (t627) {
int32_t t628 = v6733;
int32_t t629 = add_i32(t628, ((int32_t)1LL), 216);
v6733 = t629;
goto bf_join_625; } }
{
int32_t t630 = v6840;
bool t631 = t630 == ((int32_t)9LL);
if (t631) {
int32_t t632 = v6733;
bool t633 = t632 > ((int32_t)2147483643LL);
if (t633) {
return ((int32_t)-1LL);
} else {
}
int32_t t634 = v6733;
int32_t t635 = add_i32(t634, ((int32_t)4LL), 220);
v6733 = t635;
goto bf_join_625; } }
{
break;
} bf_join_625: ;
int32_t t636 = v6518;
int32_t t637 = add_i32(t636, ((int32_t)1LL), 223);
v6518 = t637;
}
} else {
}
int32_t t638 = v5897;
bool t639 = t638 == ((int32_t)0LL);
if (t639) {
v6733 = ((int32_t)0LL);
} else {
int32_t t640 = v5875;
int32_t t641 = add_i32(t640, ((int32_t)1LL), 227);
int32_t t642 = checked_index(t641, v5753.len, 227);
int32_t t643 = ((int32_t *)v5753.data)[t642];
v5800 = t643;
}
int32_t t644 = v5875;
int32_t t645 = checked_index(t644, v5768.len, 228);
int32_t t646 = v5897;
((int32_t *)v5768.data)[t645] = t646;
int32_t t647 = v5875;
int32_t t648 = add_i32(t647, ((int32_t)1LL), 229);
int32_t t649 = checked_index(t648, v5768.len, 229);
int32_t t650 = v6733;
((int32_t *)v5768.data)[t649] = t650;
}
int32_t t651 = v5816;
return t651;
}
static bool bfcore_propagate(Array v7521, int32_t v7541, int32_t v7551) {
int32_t t652 = v7541;
bool t653 = t652 >= ((int32_t)0LL);
bool t654 = t653;
if (t654) {
int32_t t655 = v7541;
int32_t t656 = checked_index(t655, v7521.len, 236);
int32_t t657 = ((int32_t *)v7521.data)[t656];
bool t658 = t657 == ((int32_t)0LL);
bool t659 = t658;
if (!t659) {
int32_t t660 = v7541;
int32_t t661 = checked_index(t660, v7521.len, 236);
int32_t t662 = ((int32_t *)v7521.data)[t661];
int32_t t663 = v7551;
bool t664 = t662 > t663;
t659 = t664; }
t654 = t659; }
if (t654) {
int32_t t665 = v7541;
int32_t t666 = checked_index(t665, v7521.len, 237);
int32_t t667 = v7551;
((int32_t *)v7521.data)[t666] = t667;
return true;
} else {
}
return false;
}
int32_t bfcore_linear(Array v7849, Array v7862) {
int32_t v7895 = ((int32_t)0LL);
for (;;) {
int32_t t668 = v7895;
int32_t t669 = v7849.len;
bool t670 = t668 < t669;
if (!(t670)) break;
int32_t t671 = v7895;
int32_t t672 = checked_index(t671, v7849.len, 246);
int32_t t673 = ((int32_t *)v7849.data)[t672];
int32_t v7942 = t673;
int32_t t674 = v7895;
int32_t t675 = add_i32(t674, ((int32_t)1LL), 247);
int32_t t676 = checked_index(t675, v7849.len, 247);
int32_t t677 = ((int32_t *)v7849.data)[t676];
int32_t v7966 = t677;
int32_t t678 = v7966;
bool t679 = t678 >= ((int32_t)0LL);
if (t679) {
int32_t t680 = v7942;
bool t681 = t680 == ((int32_t)2LL);
bool t682 = t681;
if (!t682) {
int32_t t683 = v7942;
bool t684 = t683 == ((int32_t)3LL);
t682 = t684; }
bool t685 = t682;
if (t685) {
int32_t t686 = v7966;
int32_t t687 = checked_index(t686, v7862.len, 249);
int32_t t688 = ((int32_t *)v7862.data)[t687];
bool t689 = t688 == ((int32_t)1LL);
t685 = t689; }
if (t685) {
int32_t t690 = v7895;
return t690;
} else {
}
{
int32_t t692 = v7942;
bool t693 = t692 == ((int32_t)2LL);
bool t694 = t693;
if (!t694) {
int32_t t695 = v7942;
bool t696 = t695 == ((int32_t)4LL);
t694 = t696; }
if (t694) {
int32_t t697 = v7966;
int32_t t698 = checked_index(t697, v7862.len, 252);
((int32_t *)v7862.data)[t698] = ((int32_t)1LL);
goto bf_join_691; } }
{
int32_t t699 = v7942;
bool t700 = t699 == ((int32_t)1LL);
if (t700) {
int32_t t701 = v7966;
int32_t t702 = checked_index(t701, v7862.len, 254);
((int32_t *)v7862.data)[t702] = ((int32_t)0LL);
goto bf_join_691; } }
{
} bf_join_691: ;
} else {
}
int32_t t703 = v7942;
bool t704 = t703 == ((int32_t)2LL);
bool t705 = t704;
if (t705) {
int32_t t706 = v7895;
int32_t t707 = add_i32(t706, ((int32_t)2LL), 255);
int32_t t708 = checked_index(t707, v7849.len, 255);
int32_t t709 = ((int32_t *)v7849.data)[t708];
bool t710 = t709 >= ((int32_t)0LL);
t705 = t710; }
if (t705) {
int32_t t711 = v7895;
int32_t t712 = add_i32(t711, ((int32_t)2LL), 256);
int32_t t713 = checked_index(t712, v7849.len, 256);
int32_t t714 = ((int32_t *)v7849.data)[t713];
int32_t t715 = checked_index(t714, v7862.len, 256);
((int32_t *)v7862.data)[t715] = ((int32_t)0LL);
} else {
}
int32_t t716 = v7895;
int32_t t717 = add_i32(t716, ((int32_t)4LL), 257);
v7895 = t717;
}
return ((int32_t)-1LL);
}
int32_t bfcore_ownership(Array v8323, Array v8336, Array v8349, int32_t v8369, int32_t v8378) {
int32_t t718 = v8349.len;
int32_t v8406 = t718;
int32_t t719 = v8406;
int32_t t720 = t719;
for (int32_t v8435 = ((int32_t)0LL); v8435 < t720; ++v8435) {
int32_t t721 = v8435;
int32_t t722 = checked_index(t721, v8349.len, 263);
((int32_t *)v8349.data)[t722] = ((int32_t)0LL);
}
int32_t t723 = checked_index(((int32_t)0LL), v8349.len, 264);
int32_t t724 = v8378;
((int32_t *)v8349.data)[t723] = t724;
bool v8500 = true;
for (;;) {
bool t725 = v8500;
if (!(t725)) break;
v8500 = false;
int32_t t726 = v8406;
int32_t t727 = t726;
for (int32_t v8570 = ((int32_t)0LL); v8570 < t727; ++v8570) {
int32_t t728 = v8570;
int32_t t729 = checked_index(t728, v8349.len, 269);
int32_t t730 = ((int32_t *)v8349.data)[t729];
int32_t v8597 = t730;
int32_t t731 = v8597;
bool t732 = t731 == ((int32_t)0LL);
if (t732) {
continue;
} else {
}
int32_t t733 = v8570;
int32_t t734 = mul_i32(t733, ((int32_t)4LL), 272);
int32_t v8679 = t734;
int32_t t735 = v8679;
int32_t t736 = checked_index(t735, v8323.len, 273);
int32_t t737 = ((int32_t *)v8323.data)[t736];
int32_t v8705 = t737;
for (;;) {
int32_t t738 = v8705;
int32_t t739 = v8679;
int32_t t740 = add_i32(t739, ((int32_t)1LL), 274);
int32_t t741 = checked_index(t740, v8323.len, 274);
int32_t t742 = ((int32_t *)v8323.data)[t741];
bool t743 = t738 < t742;
if (!(t743)) break;
int32_t t744 = v8705;
int32_t t745 = checked_index(t744, v8336.len, 275);
int32_t t746 = ((int32_t *)v8336.data)[t745];
int32_t v8770 = t746;
int32_t t747 = v8705;
int32_t t748 = add_i32(t747, ((int32_t)1LL), 276);
int32_t t749 = checked_index(t748, v8336.len, 276);
int32_t t750 = ((int32_t *)v8336.data)[t749];
int32_t t751 = v8369;
bool t752 = t750 == t751;
if (t752) {
int32_t t753 = v8770;
bool t754 = t753 == ((int32_t)2LL);
bool t755 = t754;
if (!t755) {
int32_t t756 = v8770;
bool t757 = t756 == ((int32_t)3LL);
t755 = t757; }
bool t758 = t755;
if (t758) {
int32_t t759 = v8597;
bool t760 = t759 == ((int32_t)1LL);
t758 = t760; }
if (t758) {
int32_t t761 = v8705;
int32_t t762 = add_i32(t761, ((int32_t)3LL), 278);
int32_t t763 = checked_index(t762, v8336.len, 278);
int32_t t764 = ((int32_t *)v8336.data)[t763];
return t764;
} else {
}
{
int32_t t766 = v8770;
bool t767 = t766 == ((int32_t)1LL);
if (t767) {
v8597 = ((int32_t)2LL);
goto bf_join_765; } }
{
int32_t t768 = v8770;
bool t769 = t768 == ((int32_t)2LL);
bool t770 = t769;
if (!t770) {
int32_t t771 = v8770;
bool t772 = t771 == ((int32_t)4LL);
t770 = t772; }
if (t770) {
v8597 = ((int32_t)1LL);
goto bf_join_765; } }
{
} bf_join_765: ;
} else {
}
int32_t t773 = v8770;
bool t774 = t773 == ((int32_t)2LL);
bool t775 = t774;
if (t775) {
int32_t t776 = v8705;
int32_t t777 = add_i32(t776, ((int32_t)2LL), 283);
int32_t t778 = checked_index(t777, v8336.len, 283);
int32_t t779 = ((int32_t *)v8336.data)[t778];
int32_t t780 = v8369;
bool t781 = t779 == t780;
t775 = t781; }
if (t775) {
v8597 = ((int32_t)2LL);
} else {
}
int32_t t782 = v8705;
int32_t t783 = add_i32(t782, ((int32_t)4LL), 285);
v8705 = t783;
}
int32_t t784 = v8679;
int32_t t785 = add_i32(t784, ((int32_t)2LL), 286);
int32_t t786 = checked_index(t785, v8323.len, 286);
int32_t t787 = ((int32_t *)v8323.data)[t786];
int32_t t788 = v8597;
bool t789 = bfcore_propagate(v8349, t787, t788);
if (t789) {
v8500 = true;
} else {
}
int32_t t790 = v8679;
int32_t t791 = add_i32(t790, ((int32_t)3LL), 288);
int32_t t792 = checked_index(t791, v8323.len, 288);
int32_t t793 = ((int32_t *)v8323.data)[t792];
int32_t t794 = v8597;
bool t795 = bfcore_propagate(v8349, t793, t794);
if (t795) {
v8500 = true;
} else {
}
}
}
return ((int32_t)-1LL);
}
int32_t bfcore_overlap(Array v9565, int32_t v9576, Array v9588, int32_t v9599) {
int32_t t796 = v9576;
int32_t t797 = checked_index(t796, v9565.len, 296);
int32_t t798 = ((int32_t *)v9565.data)[t797];
int32_t v9626 = t798;
int32_t t799 = v9599;
int32_t t800 = checked_index(t799, v9588.len, 297);
int32_t t801 = ((int32_t *)v9588.data)[t800];
int32_t v9647 = t801;
int32_t t802 = v9626;
bool t803 = t802 == ((int32_t)0LL);
bool t804 = t803;
if (!t804) {
int32_t t805 = v9647;
bool t806 = t805 == ((int32_t)0LL);
t804 = t806; }
if (t804) {
return ((int32_t)1LL);
} else {
}
int32_t t807 = v9626;
bool t808 = t807 == ((int32_t)-1LL);
bool t809 = t808;
if (t809) {
int32_t t810 = v9647;
bool t811 = t810 == ((int32_t)-1LL);
t809 = t811; }
if (t809) {
int32_t t812 = v9576;
int32_t t813 = add_i32(t812, ((int32_t)1LL), 301);
int32_t t814 = checked_index(t813, v9565.len, 301);
int32_t t815 = ((int32_t *)v9565.data)[t814];
int32_t t816 = v9576;
int32_t t817 = add_i32(t816, ((int32_t)2LL), 301);
int32_t t818 = checked_index(t817, v9565.len, 301);
int32_t t819 = ((int32_t *)v9565.data)[t818];
bool t820 = t815 == t819;
bool t821 = t820;
if (!t821) {
int32_t t822 = v9599;
int32_t t823 = add_i32(t822, ((int32_t)1LL), 301);
int32_t t824 = checked_index(t823, v9588.len, 301);
int32_t t825 = ((int32_t *)v9588.data)[t824];
int32_t t826 = v9599;
int32_t t827 = add_i32(t826, ((int32_t)2LL), 301);
int32_t t828 = checked_index(t827, v9588.len, 301);
int32_t t829 = ((int32_t *)v9588.data)[t828];
bool t830 = t825 == t829;
t821 = t830; }
if (t821) {
return ((int32_t)0LL);
} else {
}
int32_t t831 = v9576;
int32_t t832 = add_i32(t831, ((int32_t)2LL), 303);
int32_t t833 = checked_index(t832, v9565.len, 303);
int32_t t834 = ((int32_t *)v9565.data)[t833];
int32_t t835 = v9599;
int32_t t836 = add_i32(t835, ((int32_t)1LL), 303);
int32_t t837 = checked_index(t836, v9588.len, 303);
int32_t t838 = ((int32_t *)v9588.data)[t837];
bool t839 = t834 <= t838;
bool t840 = t839;
if (!t840) {
int32_t t841 = v9599;
int32_t t842 = add_i32(t841, ((int32_t)2LL), 303);
int32_t t843 = checked_index(t842, v9588.len, 303);
int32_t t844 = ((int32_t *)v9588.data)[t843];
int32_t t845 = v9576;
int32_t t846 = add_i32(t845, ((int32_t)1LL), 303);
int32_t t847 = checked_index(t846, v9565.len, 303);
int32_t t848 = ((int32_t *)v9565.data)[t847];
bool t849 = t844 <= t848;
t840 = t849; }
if (t840) {
return ((int32_t)0LL);
} else {
}
return ((int32_t)1LL);
} else {
}
int32_t t850 = v9626;
bool t851 = t850 < ((int32_t)0LL);
bool t852 = t851;
if (!t852) {
int32_t t853 = v9647;
bool t854 = t853 < ((int32_t)0LL);
t852 = t854; }
if (t852) {
return ((int32_t)1LL);
} else {
}
int32_t v9972 = ((int32_t)1LL);
for (;;) {
int32_t t855 = v9972;
int32_t t856 = v9626;
bool t857 = t855 <= t856;
bool t858 = t857;
if (t858) {
int32_t t859 = v9972;
int32_t t860 = v9647;
bool t861 = t859 <= t860;
t858 = t861; }
if (!(t858)) break;
int32_t t862 = v9576;
int32_t t863 = v9972;
int32_t t864 = add_i32(t862, t863, 310);
int32_t t865 = checked_index(t864, v9565.len, 310);
int32_t t866 = ((int32_t *)v9565.data)[t865];
int32_t t867 = v9599;
int32_t t868 = v9972;
int32_t t869 = add_i32(t867, t868, 310);
int32_t t870 = checked_index(t869, v9588.len, 310);
int32_t t871 = ((int32_t *)v9588.data)[t870];
bool t872 = t866 != t871;
if (t872) {
return ((int32_t)0LL);
} else {
}
int32_t t873 = v9972;
int32_t t874 = add_i32(t873, ((int32_t)1LL), 312);
v9972 = t874;
}
return ((int32_t)1LL);
}
int32_t bfcore_loan_block(Array v10315, Array v10331, Array v10346, Array v10365) {
int32_t t875 = v10315.len;
int32_t v10396 = t875;
for (;;) {
int32_t t876 = v10396;
bool t877 = t876 > ((int32_t)0LL);
if (!(t877)) break;
int32_t t878 = v10396;
int32_t t879 = sub_i32(t878, ((int32_t)4LL), 321);
v10396 = t879;
int32_t t880 = v10396;
int32_t t881 = add_i32(t880, ((int32_t)1LL), 322);
int32_t t882 = checked_index(t881, v10315.len, 322);
int32_t t883 = ((int32_t *)v10315.data)[t882];
int32_t v10461 = t883;
int32_t t884 = v10461;
int32_t t885 = add_i32(t884, ((int32_t)3LL), 323);
int32_t t886 = checked_index(t885, v10346.len, 323);
int32_t t887 = ((int32_t *)v10346.data)[t886];
int32_t v10492 = t887;
int32_t t888 = v10461;
int32_t t889 = add_i32(t888, ((int32_t)1LL), 324);
int32_t t890 = checked_index(t889, v10346.len, 324);
int32_t t891 = ((int32_t *)v10346.data)[t890];
int32_t v10525 = t891;
int32_t t892 = v10396;
int32_t t893 = checked_index(t892, v10315.len, 325);
int32_t t894 = ((int32_t *)v10315.data)[t893];
bool t895 = t894 == ((int32_t)5LL);
if (t895) {
int32_t t896 = v10525;
bool t897 = t896 != ((int32_t)-2LL);
if (t897) {
int32_t t898 = v10461;
int32_t t899 = add_i32(t898, ((int32_t)2LL), 327);
int32_t t900 = checked_index(t899, v10346.len, 327);
int32_t t901 = ((int32_t *)v10346.data)[t900];
int32_t v10620 = t901;
int32_t t902 = v10525;
bool t903 = t902 == ((int32_t)-1LL);
if (t903) {
int32_t t904 = v10492;
int32_t t905 = checked_index(t904, v10346.len, 329);
int32_t t906 = v10620;
((int32_t *)v10346.data)[t905] = t906;
} else {
int32_t t907 = v10525;
int32_t t908 = add_i32(t907, ((int32_t)2LL), 331);
int32_t t909 = checked_index(t908, v10346.len, 331);
int32_t t910 = v10620;
((int32_t *)v10346.data)[t909] = t910;
}
int32_t t911 = v10620;
bool t912 = t911 >= ((int32_t)0LL);
if (t912) {
int32_t t913 = v10620;
int32_t t914 = add_i32(t913, ((int32_t)1LL), 333);
int32_t t915 = checked_index(t914, v10346.len, 333);
int32_t t916 = v10525;
((int32_t *)v10346.data)[t915] = t916;
} else {
}
int32_t t917 = v10461;
int32_t t918 = add_i32(t917, ((int32_t)1LL), 334);
int32_t t919 = checked_index(t918, v10346.len, 334);
((int32_t *)v10346.data)[t919] = ((int32_t)-2LL);
} else {
}
continue;
} else {
}
int32_t t920 = v10492;
bool t921 = t920 >= ((int32_t)0LL);
bool t922 = t921;
if (t922) {
int32_t t923 = v10525;
bool t924 = t923 == ((int32_t)-2LL);
t922 = t924; }
if (t922) {
int32_t t925 = v10492;
int32_t t926 = checked_index(t925, v10346.len, 337);
int32_t t927 = ((int32_t *)v10346.data)[t926];
int32_t v10958 = t927;
int32_t t928 = v10461;
int32_t t929 = add_i32(t928, ((int32_t)1LL), 338);
int32_t t930 = checked_index(t929, v10346.len, 338);
((int32_t *)v10346.data)[t930] = ((int32_t)-1LL);
int32_t t931 = v10461;
int32_t t932 = add_i32(t931, ((int32_t)2LL), 339);
int32_t t933 = checked_index(t932, v10346.len, 339);
int32_t t934 = v10958;
((int32_t *)v10346.data)[t933] = t934;
int32_t t935 = v10958;
bool t936 = t935 >= ((int32_t)0LL);
if (t936) {
int32_t t937 = v10958;
int32_t t938 = add_i32(t937, ((int32_t)1LL), 341);
int32_t t939 = checked_index(t938, v10346.len, 341);
int32_t t940 = v10461;
((int32_t *)v10346.data)[t939] = t940;
} else {
}
int32_t t941 = v10492;
int32_t t942 = checked_index(t941, v10346.len, 342);
int32_t t943 = v10461;
((int32_t *)v10346.data)[t942] = t943;
} else {
}
int32_t t944 = v10396;
int32_t t945 = add_i32(t944, ((int32_t)2LL), 343);
int32_t t946 = checked_index(t945, v10315.len, 343);
int32_t t947 = ((int32_t *)v10315.data)[t946];
int32_t v11145 = t947;
int32_t t948 = v11145;
bool t949 = t948 < ((int32_t)0LL);
bool v11177 = t949;
bool t950 = v11177;
if (t950) {
int32_t t951 = v11145;
int32_t t952 = sub_i32(0, t951, 346);
int32_t t953 = sub_i32(t952, ((int32_t)1LL), 346);
v11145 = t953;
} else {
}
int32_t t954 = v10461;
int32_t t955 = checked_index(t954, v10346.len, 347);
int32_t t956 = ((int32_t *)v10346.data)[t955];
int32_t v11250 = t956;
for (;;) {
int32_t t957 = v11250;
bool t958 = t957 >= ((int32_t)0LL);
if (!(t958)) break;
int32_t t959 = v11250;
int32_t t960 = add_i32(t959, ((int32_t)4LL), 349);
int32_t t961 = checked_index(t960, v10346.len, 349);
int32_t t962 = ((int32_t *)v10346.data)[t961];
int32_t v11308 = t962;
int32_t t963 = v11308;
bool t964 = t963 < ((int32_t)0LL);
bool v11347 = t964;
bool t965 = v11347;
if (t965) {
int32_t t966 = v11308;
int32_t t967 = sub_i32(0, t966, 352);
int32_t t968 = sub_i32(t967, ((int32_t)1LL), 352);
v11308 = t968;
} else {
}
bool t969 = v11347;
bool t970 = t969;
if (!t970) {
bool t971 = v11177;
t970 = t971; }
bool t972 = t970;
if (t972) {
int32_t t973 = v11308;
int32_t t974 = v11145;
int32_t t975 = bfcore_overlap(v10331, t973, v10331, t974);
bool t976 = t975 == ((int32_t)1LL);
t972 = t976; }
if (t972) {
int32_t t977 = checked_index(((int32_t)0LL), v10365.len, 354);
int32_t t978 = v11250;
int32_t t979 = add_i32(t978, ((int32_t)5LL), 354);
int32_t t980 = checked_index(t979, v10346.len, 354);
int32_t t981 = ((int32_t *)v10346.data)[t980];
((int32_t *)v10365.data)[t977] = t981;
int32_t t982 = v10396;
int32_t t983 = add_i32(t982, ((int32_t)3LL), 355);
int32_t t984 = checked_index(t983, v10315.len, 355);
int32_t t985 = ((int32_t *)v10315.data)[t984];
return t985;
} else {
}
int32_t t986 = v11250;
int32_t t987 = add_i32(t986, ((int32_t)2LL), 356);
int32_t t988 = checked_index(t987, v10346.len, 356);
int32_t t989 = ((int32_t *)v10346.data)[t988];
v11250 = t989;
}
}
return ((int32_t)-1LL);
}
int32_t bfcore_loan(Array v11702, Array v11715, Array v11728, int32_t v11748, int32_t v11760, int32_t v11772, Array v11788, Array v11803) {
int32_t t990 = v11728.len;
int32_t v11833 = t990;
bool v11862 = true;
for (;;) {
bool t991 = v11862;
if (!(t991)) break;
v11862 = false;
int32_t t992 = v11833;
int32_t t993 = t992;
for (int32_t v11932 = ((int32_t)0LL); v11932 < t993; ++v11932) {
int32_t t994 = v11833;
int32_t t995 = v11932;
int32_t t996 = sub_i32(t994, t995, 366);
int32_t t997 = sub_i32(t996, ((int32_t)1LL), 366);
int32_t v11964 = t997;
int32_t t998 = v11964;
int32_t t999 = checked_index(t998, v11728.len, 367);
int32_t t1000 = ((int32_t *)v11728.data)[t999];
bool t1001 = t1000 == ((int32_t)0LL);
if (t1001) {
continue;
} else {
}
int32_t t1002 = v11964;
int32_t t1003 = mul_i32(t1002, ((int32_t)4LL), 369);
int32_t v12051 = t1003;
int32_t t1004 = v12051;
int32_t t1005 = add_i32(t1004, ((int32_t)2LL), 370);
int32_t t1006 = checked_index(t1005, v11702.len, 370);
int32_t t1007 = ((int32_t *)v11702.data)[t1006];
int32_t v12077 = t1007;
int32_t t1008 = v12051;
int32_t t1009 = add_i32(t1008, ((int32_t)3LL), 371);
int32_t t1010 = checked_index(t1009, v11702.len, 371);
int32_t t1011 = ((int32_t *)v11702.data)[t1010];
int32_t v12108 = t1011;
int32_t t1012 = v12077;
bool t1013 = t1012 >= ((int32_t)0LL);
bool t1014 = t1013;
if (t1014) {
int32_t t1015 = v12077;
int32_t t1016 = checked_index(t1015, v11728.len, 372);
int32_t t1017 = ((int32_t *)v11728.data)[t1016];
bool t1018 = t1017 == ((int32_t)2LL);
t1014 = t1018; }
bool t1019 = t1014;
if (!t1019) {
int32_t t1020 = v12108;
bool t1021 = t1020 >= ((int32_t)0LL);
bool t1022 = t1021;
if (t1022) {
int32_t t1023 = v12108;
int32_t t1024 = checked_index(t1023, v11728.len, 372);
int32_t t1025 = ((int32_t *)v11728.data)[t1024];
bool t1026 = t1025 == ((int32_t)2LL);
t1022 = t1026; }
t1019 = t1022; }
bool v12139 = t1019;
int32_t t1027 = v12051;
int32_t t1028 = add_i32(t1027, ((int32_t)1LL), 373);
int32_t t1029 = checked_index(t1028, v11702.len, 373);
int32_t t1030 = ((int32_t *)v11702.data)[t1029];
int32_t v12221 = t1030;
for (;;) {
int32_t t1031 = v12221;
int32_t t1032 = v12051;
int32_t t1033 = checked_index(t1032, v11702.len, 374);
int32_t t1034 = ((int32_t *)v11702.data)[t1033];
bool t1035 = t1031 > t1034;
if (!(t1035)) break;
int32_t t1036 = v12221;
int32_t t1037 = sub_i32(t1036, ((int32_t)4LL), 375);
v12221 = t1037;
int32_t t1038 = v12221;
int32_t t1039 = checked_index(t1038, v11715.len, 376);
int32_t t1040 = ((int32_t *)v11715.data)[t1039];
int32_t v12309 = t1040;
int32_t t1041 = v12221;
int32_t t1042 = add_i32(t1041, ((int32_t)1LL), 377);
int32_t t1043 = checked_index(t1042, v11715.len, 377);
int32_t t1044 = ((int32_t *)v11715.data)[t1043];
int32_t v12341 = t1044;
{
int32_t t1046 = v12309;
bool t1047 = t1046 == ((int32_t)5LL);
bool t1048 = t1047;
if (t1048) {
int32_t t1049 = v12341;
int32_t t1050 = v11748;
bool t1051 = t1049 == t1050;
t1048 = t1051; }
if (t1048) {
v12139 = false;
goto bf_join_1045; } }
{
int32_t t1052 = v12309;
bool t1053 = t1052 == ((int32_t)6LL);
if (t1053) {
{
int32_t t1055 = v12341;
int32_t t1056 = v11748;
bool t1057 = t1055 == t1056;
if (t1057) {
v12139 = true;
goto bf_join_1054; } }
{
bool t1058 = v12139;
bool t1059 = t1058;
if (t1059) {
int32_t t1060 = v12341;
int32_t t1061 = v11760;
bool t1062 = t1060 == t1061;
t1059 = t1062; }
if (t1059) {
int32_t t1063 = v12221;
int32_t t1064 = add_i32(t1063, ((int32_t)2LL), 384);
int32_t t1065 = checked_index(t1064, v11715.len, 384);
int32_t t1066 = ((int32_t *)v11715.data)[t1065];
int32_t v12615 = t1066;
int32_t t1067 = v12615;
bool t1068 = t1067 < ((int32_t)0LL);
bool v12660 = t1068;
bool t1069 = v12660;
if (t1069) {
int32_t t1070 = v12615;
int32_t t1071 = sub_i32(0, t1070, 387);
int32_t t1072 = sub_i32(t1071, ((int32_t)1LL), 387);
v12615 = t1072;
} else {
}
int32_t t1073 = v11772;
bool t1074 = t1073 == ((int32_t)1LL);
bool t1075 = t1074;
if (!t1075) {
bool t1076 = v12660;
t1075 = t1076; }
bool t1077 = t1075;
if (t1077) {
int32_t t1078 = v12615;
int32_t t1079 = bfcore_overlap(v11803, ((int32_t)0LL), v11788, t1078);
bool t1080 = t1079 == ((int32_t)1LL);
t1077 = t1080; }
if (t1077) {
int32_t t1081 = v12221;
int32_t t1082 = add_i32(t1081, ((int32_t)3LL), 389);
int32_t t1083 = checked_index(t1082, v11715.len, 389);
int32_t t1084 = ((int32_t *)v11715.data)[t1083];
return t1084;
} else {
}
goto bf_join_1054; } }
{
} bf_join_1054: ;
goto bf_join_1045; } }
{
} bf_join_1045: ;
}
bool t1085 = v12139;
bool t1086 = t1085;
if (t1086) {
int32_t t1087 = v11964;
int32_t t1088 = checked_index(t1087, v11728.len, 390);
int32_t t1089 = ((int32_t *)v11728.data)[t1088];
bool t1090 = t1089 != ((int32_t)2LL);
t1086 = t1090; }
if (t1086) {
int32_t t1091 = v11964;
int32_t t1092 = checked_index(t1091, v11728.len, 391);
((int32_t *)v11728.data)[t1092] = ((int32_t)2LL);
v11862 = true;
} else {
}
}
}
return ((int32_t)-1LL);
}
int32_t bfcore_binary_rule(const char * v13161, int32_t v13170) {
{
bool t1094 = strcmp(v13161, "\075\075") == 0;
bool t1095 = t1094;
if (!t1095) {
bool t1096 = strcmp(v13161, "\041\075") == 0;
t1095 = t1096; }
if (t1095) {
int32_t t1097 = v13170;
bool t1098 = t1097 != ((int32_t)5LL);
if (t1098) {
return ((int32_t)1LL);
} else {
}
goto bf_join_1093; } }
{
bool t1099 = strcmp(v13161, "\046\046") == 0;
bool t1100 = t1099;
if (!t1100) {
bool t1101 = strcmp(v13161, "\174\174") == 0;
t1100 = t1101; }
if (t1100) {
int32_t t1102 = v13170;
bool t1103 = t1102 == ((int32_t)3LL);
if (t1103) {
return ((int32_t)1LL);
} else {
}
goto bf_join_1093; } }
{
int32_t t1104 = v13170;
bool t1105 = t1104 == ((int32_t)1LL);
bool t1106 = t1105;
if (!t1106) {
int32_t t1107 = v13170;
bool t1108 = t1107 == ((int32_t)2LL);
t1106 = t1108; }
if (t1106) {
bool t1109 = strcmp(v13161, "\074") == 0;
bool t1110 = t1109;
if (!t1110) {
bool t1111 = strcmp(v13161, "\076") == 0;
t1110 = t1111; }
bool t1112 = t1110;
if (!t1112) {
bool t1113 = strcmp(v13161, "\074\075") == 0;
t1112 = t1113; }
bool t1114 = t1112;
if (!t1114) {
bool t1115 = strcmp(v13161, "\076\075") == 0;
t1114 = t1115; }
if (t1114) {
return ((int32_t)1LL);
} else {
}
bool t1116 = strcmp(v13161, "\053") == 0;
bool t1117 = t1116;
if (!t1117) {
bool t1118 = strcmp(v13161, "\055") == 0;
t1117 = t1118; }
bool t1119 = t1117;
if (!t1119) {
bool t1120 = strcmp(v13161, "\052") == 0;
t1119 = t1120; }
bool t1121 = t1119;
if (!t1121) {
bool t1122 = strcmp(v13161, "\057") == 0;
t1121 = t1122; }
bool t1123 = t1121;
if (!t1123) {
bool t1124 = strcmp(v13161, "\045") == 0;
bool t1125 = t1124;
if (t1125) {
int32_t t1126 = v13170;
bool t1127 = t1126 == ((int32_t)1LL);
t1125 = t1127; }
t1123 = t1125; }
if (t1123) {
return ((int32_t)2LL);
} else {
}
goto bf_join_1093; } }
{
} bf_join_1093: ;
return ((int32_t)0LL);
}
int32_t bfcore_postfix(Array v13723, Array v13739) {
int32_t t1128 = v13723.len;
int32_t v13773 = t1128;
int32_t t1129 = v13739.len;
int32_t v13802 = t1129;
int32_t t1130 = v13802;
int32_t v13835 = t1130;
int32_t v13855 = ((int32_t)0LL);
int32_t t1131 = v13773;
int32_t t1132 = t1131;
bool more13869 = ((int32_t)0LL) <= t1132; for (int32_t v13869=((int32_t)0LL); more13869; more13869=(v13869!=t1132), v13869+=more13869) {
int32_t t1133 = v13855;
int32_t t1134 = checked_index(t1133, v13739.len, 419);
int32_t t1135 = v13869;
((int32_t *)v13739.data)[t1134] = t1135;
int32_t t1136 = v13855;
int32_t t1137 = add_i32(t1136, ((int32_t)1LL), 420);
v13855 = t1137;
for (;;) {
int32_t t1138 = v13835;
int32_t t1139 = v13802;
bool t1140 = t1138 < t1139;
if (!(t1140)) break;
int32_t t1141 = v13835;
int32_t t1142 = checked_index(t1141, v13739.len, 422);
int32_t t1143 = ((int32_t *)v13739.data)[t1142];
int32_t v13961 = t1143;
int32_t t1144 = v13869;
int32_t t1145 = v13773;
bool t1146 = t1144 < t1145;
bool t1147 = t1146;
if (t1147) {
int32_t t1148 = v13961;
int32_t t1149 = checked_index(t1148, v13723.len, 423);
int32_t t1150 = ((int32_t *)v13723.data)[t1149];
int32_t t1151 = v13869;
int32_t t1152 = checked_index(t1151, v13723.len, 423);
int32_t t1153 = ((int32_t *)v13723.data)[t1152];
bool t1154 = t1150 < t1153;
t1147 = t1154; }
if (t1147) {
break;
} else {
}
int32_t t1155 = v13855;
int32_t t1156 = checked_index(t1155, v13739.len, 425);
int32_t t1157 = v13961;
int32_t t1158 = sub_i32(0, t1157, 425);
int32_t t1159 = sub_i32(t1158, ((int32_t)1LL), 425);
((int32_t *)v13739.data)[t1156] = t1159;
int32_t t1160 = v13855;
int32_t t1161 = add_i32(t1160, ((int32_t)1LL), 426);
v13855 = t1161;
int32_t t1162 = v13835;
int32_t t1163 = add_i32(t1162, ((int32_t)1LL), 427);
v13835 = t1163;
}
int32_t t1164 = v13869;
int32_t t1165 = v13773;
bool t1166 = t1164 < t1165;
if (t1166) {
int32_t t1167 = v13835;
int32_t t1168 = sub_i32(t1167, ((int32_t)1LL), 429);
v13835 = t1168;
int32_t t1169 = v13835;
int32_t t1170 = checked_index(t1169, v13739.len, 430);
int32_t t1171 = v13869;
((int32_t *)v13739.data)[t1170] = t1171;
} else {
}
}
int32_t t1172 = v13855;
return t1172;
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
int32_t t1173 = v14446.len;
int32_t t1174 = t1173;
for (int32_t v14731 = ((int32_t)0LL); v14731 < t1174; ++v14731) {
int32_t t1175 = v14731;
int32_t t1176 = mul_i32(((int32_t)2LL), t1175, 450);
int32_t t1177 = checked_index(t1176, v14430.len, 450);
int32_t t1178 = ((int32_t *)v14430.data)[t1177];
int32_t v14769 = t1178;
int32_t t1179 = v14731;
int32_t t1180 = mul_i32(((int32_t)2LL), t1179, 451);
int32_t t1181 = add_i32(t1180, ((int32_t)1LL), 451);
int32_t t1182 = checked_index(t1181, v14430.len, 451);
int32_t t1183 = ((int32_t *)v14430.data)[t1182];
int32_t v14802 = t1183;
int32_t v14841 = ((int32_t)0LL);
int32_t t1184 = v14802;
bool t1185 = t1184 >= ((int32_t)0LL);
bool t1186 = t1185;
if (t1186) {
int32_t t1187 = v14639;
bool t1188 = t1187 == ((int32_t)0LL);
t1186 = t1188; }
if (t1186) {
int32_t t1189 = v14712;
bool t1190 = t1189 == ((int32_t)1LL);
if (t1190) {
int32_t t1191 = v14769;
bool t1192 = t1191 == ((int32_t)0LL);
bool t1193 = t1192;
if (!t1193) {
int32_t t1194 = v14802;
int32_t t1195 = v14677;
bool t1196 = t1194 <= t1195;
t1193 = t1196; }
if (t1193) {
int32_t t1197 = checked_index(((int32_t)0LL), v14446.len, 456);
int32_t t1198 = v14731;
((int32_t *)v14446.data)[t1197] = t1198;
return ((int32_t)1LL);
} else {
}
int32_t t1199 = v14696;
int32_t t1200 = checked_index(t1199, v14466.len, 458);
int32_t t1201 = v14658;
((int32_t *)v14466.data)[t1200] = t1201;
int32_t t1202 = v14696;
int32_t t1203 = add_i32(t1202, ((int32_t)1LL), 459);
int32_t t1204 = checked_index(t1203, v14466.len, 459);
int32_t t1205 = v14677;
((int32_t *)v14466.data)[t1204] = t1205;
int32_t t1206 = v14696;
int32_t t1207 = add_i32(t1206, ((int32_t)2LL), 460);
int32_t t1208 = checked_index(t1207, v14466.len, 460);
int32_t t1209 = v14802;
((int32_t *)v14466.data)[t1208] = t1209;
int32_t t1210 = v14696;
int32_t t1211 = add_i32(t1210, ((int32_t)3LL), 461);
v14696 = t1211;
v14841 = ((int32_t)-1LL);
} else {
int32_t t1212 = v14712;
bool t1213 = t1212 != ((int32_t)0LL);
bool t1214 = t1213;
if (t1214) {
int32_t t1215 = v14712;
bool t1216 = t1215 != ((int32_t)2LL);
t1214 = t1216; }
bool t1217 = t1214;
if (t1217) {
int32_t t1218 = v14712;
bool t1219 = t1218 != ((int32_t)3LL);
t1217 = t1219; }
bool t1220 = t1217;
if (t1220) {
int32_t t1221 = v14712;
bool t1222 = t1221 != ((int32_t)4LL);
t1220 = t1222; }
bool t1223 = t1220;
if (t1223) {
int32_t t1224 = v14769;
bool t1225 = t1224 != ((int32_t)2LL);
t1223 = t1225; }
if (t1223) {
v14841 = ((int32_t)1LL);
} else {
}
for (;;) {
int32_t t1226 = v14696;
bool t1227 = t1226 > ((int32_t)0LL);
bool t1228 = t1227;
if (t1228) {
int32_t t1229 = v14696;
int32_t t1230 = sub_i32(t1229, ((int32_t)3LL), 466);
int32_t t1231 = checked_index(t1230, v14466.len, 466);
int32_t t1232 = ((int32_t *)v14466.data)[t1231];
int32_t t1233 = v14658;
bool t1234 = t1232 == t1233;
t1228 = t1234; }
if (!(t1228)) break;
int32_t t1235 = v14769;
bool t1236 = t1235 != ((int32_t)0LL);
bool t1237 = t1236;
if (t1237) {
int32_t t1238 = v14802;
int32_t t1239 = v14696;
int32_t t1240 = sub_i32(t1239, ((int32_t)1LL), 467);
int32_t t1241 = checked_index(t1240, v14466.len, 467);
int32_t t1242 = ((int32_t *)v14466.data)[t1241];
bool t1243 = t1238 >= t1242;
t1237 = t1243; }
if (t1237) {
break;
} else {
}
int32_t t1244 = v14769;
bool t1245 = t1244 != ((int32_t)0LL);
bool t1246 = t1245;
if (t1246) {
int32_t t1247 = v14802;
int32_t t1248 = v14696;
int32_t t1249 = sub_i32(t1248, ((int32_t)2LL), 469);
int32_t t1250 = checked_index(t1249, v14466.len, 469);
int32_t t1251 = ((int32_t *)v14466.data)[t1250];
bool t1252 = t1247 > t1251;
t1246 = t1252; }
if (t1246) {
int32_t t1253 = checked_index(((int32_t)0LL), v14446.len, 470);
int32_t t1254 = v14731;
((int32_t *)v14446.data)[t1253] = t1254;
return ((int32_t)2LL);
} else {
}
int32_t t1255 = v14696;
int32_t t1256 = sub_i32(t1255, ((int32_t)3LL), 472);
v14696 = t1256;
int32_t t1257 = v14841;
int32_t t1258 = add_i32(t1257, ((int32_t)2LL), 473);
v14841 = t1258;
}
int32_t t1259 = v14769;
bool t1260 = t1259 != ((int32_t)0LL);
if (t1260) {
int32_t t1261 = v14696;
bool t1262 = t1261 > ((int32_t)0LL);
bool t1263 = t1262;
if (t1263) {
int32_t t1264 = v14696;
int32_t t1265 = sub_i32(t1264, ((int32_t)3LL), 475);
int32_t t1266 = checked_index(t1265, v14466.len, 475);
int32_t t1267 = ((int32_t *)v14466.data)[t1266];
int32_t t1268 = v14658;
bool t1269 = t1267 == t1268;
t1263 = t1269; }
bool v15748 = t1263;
bool t1270 = v15748;
bool t1271 = t1270;
if (t1271) {
int32_t t1272 = v14696;
int32_t t1273 = sub_i32(t1272, ((int32_t)1LL), 476);
int32_t t1274 = checked_index(t1273, v14466.len, 476);
int32_t t1275 = ((int32_t *)v14466.data)[t1274];
int32_t t1276 = v14802;
bool t1277 = t1275 != t1276;
t1271 = t1277; }
bool t1278 = t1271;
if (!t1278) {
bool t1279 = v15748;
bool t1280 = !(t1279);
bool t1281 = t1280;
if (t1281) {
int32_t t1282 = v14658;
bool t1283 = t1282 == ((int32_t)0LL);
t1281 = t1283; }
bool t1284 = t1281;
if (t1284) {
int32_t t1285 = v14802;
bool t1286 = t1285 != ((int32_t)0LL);
t1284 = t1286; }
t1278 = t1284; }
if (t1278) {
int32_t t1287 = checked_index(((int32_t)0LL), v14446.len, 477);
int32_t t1288 = v14731;
((int32_t *)v14446.data)[t1287] = t1288;
return ((int32_t)3LL);
} else {
}
} else {
}
}
int32_t t1289 = v14802;
v14677 = t1289;
} else {
}
{
int32_t t1291 = v14769;
bool t1292 = t1291 == ((int32_t)5LL);
if (t1292) {
int32_t t1293 = v14639;
int32_t t1294 = add_i32(t1293, ((int32_t)1LL), 481);
v14639 = t1294;
goto bf_join_1290; } }
{
int32_t t1295 = v14769;
bool t1296 = t1295 == ((int32_t)6LL);
bool t1297 = t1296;
if (t1297) {
int32_t t1298 = v14639;
bool t1299 = t1298 > ((int32_t)0LL);
t1297 = t1299; }
if (t1297) {
int32_t t1300 = v14639;
int32_t t1301 = sub_i32(t1300, ((int32_t)1LL), 483);
v14639 = t1301;
goto bf_join_1290; } }
{
int32_t t1302 = v14769;
bool t1303 = t1302 == ((int32_t)2LL);
if (t1303) {
int32_t t1304 = v14658;
int32_t t1305 = add_i32(t1304, ((int32_t)1LL), 485);
v14658 = t1305;
goto bf_join_1290; } }
{
int32_t t1306 = v14769;
bool t1307 = t1306 == ((int32_t)3LL);
if (t1307) {
int32_t t1308 = v14696;
bool t1309 = t1308 > ((int32_t)0LL);
bool t1310 = t1309;
if (t1310) {
int32_t t1311 = v14696;
int32_t t1312 = sub_i32(t1311, ((int32_t)3LL), 487);
int32_t t1313 = checked_index(t1312, v14466.len, 487);
int32_t t1314 = ((int32_t *)v14466.data)[t1313];
int32_t t1315 = v14658;
bool t1316 = t1314 == t1315;
t1310 = t1316; }
if (t1310) {
int32_t t1317 = checked_index(((int32_t)0LL), v14446.len, 488);
int32_t t1318 = v14731;
((int32_t *)v14446.data)[t1317] = t1318;
return ((int32_t)4LL);
} else {
}
int32_t t1319 = v14658;
bool t1320 = t1319 > ((int32_t)0LL);
if (t1320) {
int32_t t1321 = v14658;
int32_t t1322 = sub_i32(t1321, ((int32_t)1LL), 491);
v14658 = t1322;
} else {
}
goto bf_join_1290; } }
{
} bf_join_1290: ;
int32_t t1323 = v14731;
int32_t t1324 = v14841;
((int32_t *)v14446.data)[t1323] = t1324;
int32_t t1325 = v14769;
v14712 = t1325;
}
return ((int32_t)0LL);
}
int32_t bfcore_assemble(Array v16547, Array v16562, int32_t v16578, Array v16589) {
int32_t v16623 = ((int32_t)0LL);
int32_t t1326 = v16562.len;
int32_t t1327 = t1326;
for (int32_t v16637 = ((int32_t)0LL); v16637 < t1327; ++v16637) {
int32_t t1328 = v16637;
int32_t t1329 = ((int32_t *)v16562.data)[t1328];
int32_t v16675 = t1329;
int32_t t1330 = v16578;
int32_t v16705 = t1330;
int32_t t1331 = v16578;
int32_t v16728 = t1331;
int32_t t1332 = v16637;
int32_t t1333 = mul_i32(t1332, ((int32_t)2LL), 504);
int32_t t1334 = v16547.len;
bool t1335 = t1333 < t1334;
if (t1335) {
int32_t t1336 = v16637;
int32_t t1337 = mul_i32(((int32_t)2LL), t1336, 505);
int32_t t1338 = checked_index(t1337, v16547.len, 505);
int32_t t1339 = ((int32_t *)v16547.data)[t1338];
v16705 = t1339;
int32_t t1340 = v16637;
int32_t t1341 = mul_i32(((int32_t)2LL), t1340, 506);
int32_t t1342 = add_i32(t1341, ((int32_t)1LL), 506);
int32_t t1343 = checked_index(t1342, v16547.len, 506);
int32_t t1344 = ((int32_t *)v16547.data)[t1343];
v16728 = t1344;
} else {
}
int32_t t1345 = v16675;
bool t1346 = t1345 < ((int32_t)0LL);
if (t1346) {
int32_t t1347 = v16623;
int32_t t1348 = sub_i32(t1347, ((int32_t)1LL), 508);
int32_t t1349 = checked_index(t1348, v16589.len, 508);
((int32_t *)v16589.data)[t1349] = ((int32_t)-1LL);
} else {
int32_t t1350 = v16675;
int32_t t1351 = rem_i32(t1350, ((int32_t)2LL), 510);
bool t1352 = t1351 == ((int32_t)1LL);
if (t1352) {
int32_t t1353 = v16623;
int32_t t1354 = checked_index(t1353, v16589.len, 511);
int32_t t1355 = v16637;
int32_t t1356 = mul_i32(t1355, ((int32_t)2LL), 511);
int32_t t1357 = sub_i32(t1356, ((int32_t)1LL), 511);
int32_t t1358 = checked_index(t1357, v16547.len, 511);
int32_t t1359 = ((int32_t *)v16547.data)[t1358];
((int32_t *)v16589.data)[t1354] = t1359;
int32_t t1360 = v16623;
int32_t t1361 = add_i32(t1360, ((int32_t)1LL), 512);
int32_t t1362 = checked_index(t1361, v16589.len, 512);
((int32_t *)v16589.data)[t1362] = ((int32_t)-2LL);
int32_t t1363 = v16623;
int32_t t1364 = add_i32(t1363, ((int32_t)2LL), 513);
v16623 = t1364;
} else {
}
int32_t t1365 = v16675;
int32_t t1366 = div_i32(t1365, ((int32_t)2LL), 514);
int32_t v17058 = t1366;
for (;;) {
int32_t t1367 = v17058;
bool t1368 = t1367 > ((int32_t)0LL);
if (!(t1368)) break;
int32_t t1369 = v16623;
int32_t t1370 = checked_index(t1369, v16589.len, 516);
int32_t t1371 = v16705;
((int32_t *)v16589.data)[t1370] = t1371;
int32_t t1372 = v16623;
int32_t t1373 = add_i32(t1372, ((int32_t)1LL), 517);
int32_t t1374 = checked_index(t1373, v16589.len, 517);
((int32_t *)v16589.data)[t1374] = ((int32_t)-3LL);
int32_t t1375 = v16623;
int32_t t1376 = add_i32(t1375, ((int32_t)2LL), 518);
v16623 = t1376;
int32_t t1377 = v17058;
int32_t t1378 = sub_i32(t1377, ((int32_t)1LL), 519);
v17058 = t1378;
}
}
int32_t t1379 = v16623;
int32_t t1380 = checked_index(t1379, v16589.len, 520);
int32_t t1381 = v16705;
((int32_t *)v16589.data)[t1380] = t1381;
int32_t t1382 = v16623;
int32_t t1383 = add_i32(t1382, ((int32_t)1LL), 521);
int32_t t1384 = checked_index(t1383, v16589.len, 521);
int32_t t1385 = v16728;
((int32_t *)v16589.data)[t1384] = t1385;
int32_t t1386 = v16623;
int32_t t1387 = add_i32(t1386, ((int32_t)2LL), 522);
v16623 = t1387;
}
int32_t t1388 = v16623;
return t1388;
}
int32_t bfcore_type_order(Array v17596, Array v17615, Array v17630) {
int32_t t1389 = v17630.len;
int32_t v17663 = t1389;
int32_t v17691 = ((int32_t)0LL);
int32_t t1390 = v17663;
int32_t t1391 = t1390;
for (int32_t v17708 = ((int32_t)0LL); v17708 < t1391; ++v17708) {
int32_t t1392 = v17708;
int32_t t1393 = mul_i32(t1392, ((int32_t)4LL), 533);
int32_t v17731 = t1393;
int32_t t1394 = v17731;
int32_t t1395 = checked_index(t1394, v17596.len, 534);
int32_t t1396 = ((int32_t *)v17596.data)[t1395];
bool t1397 = t1396 > ((int32_t)65536LL);
if (t1397) {
int32_t t1398 = checked_index(((int32_t)0LL), v17630.len, 535);
int32_t t1399 = v17708;
((int32_t *)v17630.data)[t1398] = t1399;
return ((int32_t)-1LL);
} else {
}
int32_t t1400 = v17731;
int32_t t1401 = add_i32(t1400, ((int32_t)1LL), 537);
int32_t t1402 = checked_index(t1401, v17596.len, 537);
int32_t t1403 = ((int32_t *)v17596.data)[t1402];
bool t1404 = t1403 == ((int32_t)0LL);
if (t1404) {
int32_t t1405 = v17691;
int32_t t1406 = checked_index(t1405, v17630.len, 538);
int32_t t1407 = v17708;
((int32_t *)v17630.data)[t1406] = t1407;
int32_t t1408 = v17691;
int32_t t1409 = add_i32(t1408, ((int32_t)1LL), 539);
v17691 = t1409;
} else {
}
}
int32_t v17902 = ((int32_t)0LL);
for (;;) {
int32_t t1410 = v17902;
int32_t t1411 = v17691;
bool t1412 = t1410 < t1411;
if (!(t1412)) break;
int32_t t1413 = v17902;
int32_t t1414 = checked_index(t1413, v17630.len, 542);
int32_t t1415 = ((int32_t *)v17630.data)[t1414];
int32_t t1416 = mul_i32(t1415, ((int32_t)4LL), 542);
int32_t v17946 = t1416;
int32_t t1417 = v17902;
int32_t t1418 = add_i32(t1417, ((int32_t)1LL), 543);
v17902 = t1418;
int32_t t1419 = v17946;
int32_t t1420 = add_i32(t1419, ((int32_t)2LL), 544);
int32_t t1421 = checked_index(t1420, v17596.len, 544);
int32_t t1422 = ((int32_t *)v17596.data)[t1421];
int32_t v17996 = t1422;
for (;;) {
int32_t t1423 = v17996;
bool t1424 = t1423 >= ((int32_t)0LL);
if (!(t1424)) break;
int32_t t1425 = v17996;
int32_t t1426 = checked_index(t1425, v17615.len, 546);
int32_t t1427 = ((int32_t *)v17615.data)[t1426];
int32_t v18051 = t1427;
int32_t t1428 = v18051;
int32_t t1429 = mul_i32(t1428, ((int32_t)4LL), 547);
int32_t v18085 = t1429;
int32_t t1430 = v18085;
int32_t t1431 = checked_index(t1430, v17596.len, 548);
int32_t t1432 = ((int32_t *)v17596.data)[t1431];
int32_t t1433 = v17946;
int32_t t1434 = checked_index(t1433, v17596.len, 548);
int32_t t1435 = ((int32_t *)v17596.data)[t1434];
int32_t t1436 = sub_i32(((int32_t)65536LL), t1435, 548);
bool t1437 = t1432 > t1436;
if (t1437) {
int32_t t1438 = checked_index(((int32_t)0LL), v17630.len, 549);
int32_t t1439 = v18051;
((int32_t *)v17630.data)[t1438] = t1439;
return ((int32_t)-1LL);
} else {
}
int32_t t1440 = v18085;
int32_t t1441 = checked_index(t1440, v17596.len, 551);
int32_t t1442 = ((int32_t *)v17596.data)[t1441];
int32_t t1443 = v17946;
int32_t t1444 = checked_index(t1443, v17596.len, 551);
int32_t t1445 = ((int32_t *)v17596.data)[t1444];
((int32_t *)v17596.data)[t1441] = add_i32(t1442, t1445, 551);
int32_t t1446 = v18085;
int32_t t1447 = add_i32(t1446, ((int32_t)3LL), 552);
int32_t t1448 = checked_index(t1447, v17596.len, 552);
int32_t t1449 = ((int32_t *)v17596.data)[t1448];
int32_t t1450 = v17946;
int32_t t1451 = add_i32(t1450, ((int32_t)3LL), 552);
int32_t t1452 = checked_index(t1451, v17596.len, 552);
int32_t t1453 = ((int32_t *)v17596.data)[t1452];
bool t1454 = t1449 <= t1453;
if (t1454) {
int32_t t1455 = v18085;
int32_t t1456 = add_i32(t1455, ((int32_t)3LL), 553);
int32_t t1457 = checked_index(t1456, v17596.len, 553);
int32_t t1458 = v17946;
int32_t t1459 = add_i32(t1458, ((int32_t)3LL), 553);
int32_t t1460 = checked_index(t1459, v17596.len, 553);
int32_t t1461 = ((int32_t *)v17596.data)[t1460];
int32_t t1462 = add_i32(t1461, ((int32_t)1LL), 553);
((int32_t *)v17596.data)[t1457] = t1462;
} else {
}
int32_t t1463 = v18085;
int32_t t1464 = add_i32(t1463, ((int32_t)3LL), 554);
int32_t t1465 = checked_index(t1464, v17596.len, 554);
int32_t t1466 = ((int32_t *)v17596.data)[t1465];
bool t1467 = t1466 > ((int32_t)64LL);
if (t1467) {
int32_t t1468 = checked_index(((int32_t)0LL), v17630.len, 555);
int32_t t1469 = v18051;
((int32_t *)v17630.data)[t1468] = t1469;
return ((int32_t)-3LL);
} else {
}
int32_t t1470 = v18085;
int32_t t1471 = add_i32(t1470, ((int32_t)1LL), 557);
int32_t t1472 = checked_index(t1471, v17596.len, 557);
int32_t t1473 = ((int32_t *)v17596.data)[t1472];
((int32_t *)v17596.data)[t1472] = sub_i32(t1473, ((int32_t)1LL), 557);
int32_t t1474 = v18085;
int32_t t1475 = add_i32(t1474, ((int32_t)1LL), 558);
int32_t t1476 = checked_index(t1475, v17596.len, 558);
int32_t t1477 = ((int32_t *)v17596.data)[t1476];
bool t1478 = t1477 == ((int32_t)0LL);
if (t1478) {
int32_t t1479 = v17691;
int32_t t1480 = checked_index(t1479, v17630.len, 559);
int32_t t1481 = v18051;
((int32_t *)v17630.data)[t1480] = t1481;
int32_t t1482 = v17691;
int32_t t1483 = add_i32(t1482, ((int32_t)1LL), 560);
v17691 = t1483;
} else {
}
int32_t t1484 = v17996;
int32_t t1485 = add_i32(t1484, ((int32_t)1LL), 561);
int32_t t1486 = checked_index(t1485, v17615.len, 561);
int32_t t1487 = ((int32_t *)v17615.data)[t1486];
v17996 = t1487;
}
}
int32_t t1488 = v17691;
int32_t t1489 = v17663;
bool t1490 = t1488 < t1489;
if (t1490) {
int32_t t1491 = v17663;
int32_t t1492 = t1491;
for (int32_t v18603 = ((int32_t)0LL); v18603 < t1492; ++v18603) {
int32_t t1493 = v18603;
int32_t t1494 = mul_i32(t1493, ((int32_t)4LL), 564);
int32_t t1495 = add_i32(t1494, ((int32_t)1LL), 564);
int32_t t1496 = checked_index(t1495, v17596.len, 564);
int32_t t1497 = ((int32_t *)v17596.data)[t1496];
bool t1498 = t1497 > ((int32_t)0LL);
if (t1498) {
int32_t t1499 = checked_index(((int32_t)0LL), v17630.len, 565);
int32_t t1500 = v18603;
((int32_t *)v17630.data)[t1499] = t1500;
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
int32_t t1501 = v19006;
bool t1502 = t1501 != ((int32_t)0LL);
if (t1502) {
v19049 = ((int32_t)6LL);
v19066 = ((int32_t)7LL);
} else {
}
int32_t t1503 = checked_index(((int32_t)0LL), v19017.len, 579);
((int32_t *)v19017.data)[t1503] = ((int32_t)0LL);
int32_t t1504 = checked_index(((int32_t)1LL), v19017.len, 580);
((int32_t *)v19017.data)[t1504] = ((int32_t)-1LL);
int32_t t1505 = checked_index(((int32_t)0LL), v18990.len, 581);
int32_t t1506 = ((int32_t *)v18990.data)[t1505];
bool t1507 = t1506 != ((int32_t)1LL);
bool t1508 = t1507;
if (t1508) {
int32_t t1509 = checked_index(((int32_t)0LL), v18990.len, 581);
int32_t t1510 = ((int32_t *)v18990.data)[t1509];
bool t1511 = t1510 != ((int32_t)2LL);
t1508 = t1511; }
if (t1508) {
return ((int32_t)-1LL);
} else {
}
int32_t t1512 = checked_index(((int32_t)0LL), v19017.len, 583);
((int32_t *)v19017.data)[t1512] = ((int32_t)1LL);
int32_t t1513 = checked_index(((int32_t)1LL), v18990.len, 584);
int32_t t1514 = ((int32_t *)v18990.data)[t1513];
int32_t t1515 = v19049;
bool t1516 = t1514 != t1515;
if (t1516) {
int32_t t1517 = v19049;
int32_t t1518 = sub_i32(0, t1517, 585);
return t1518;
} else {
}
int32_t v19286 = ((int32_t)2LL);
int32_t v19300 = ((int32_t)2LL);
for (;;) {
int32_t t1519 = v19286;
int32_t t1520 = checked_index(t1519, v18990.len, 588);
int32_t t1521 = ((int32_t *)v18990.data)[t1520];
int32_t t1522 = v19066;
bool t1523 = t1521 != t1522;
if (!(t1523)) break;
int32_t t1524 = checked_index(((int32_t)0LL), v19017.len, 589);
int32_t t1525 = v19286;
((int32_t *)v19017.data)[t1524] = t1525;
int32_t t1526 = v19286;
int32_t t1527 = checked_index(t1526, v18990.len, 590);
int32_t t1528 = ((int32_t *)v18990.data)[t1527];
bool t1529 = t1528 != ((int32_t)1LL);
bool t1530 = t1529;
if (t1530) {
int32_t t1531 = v19286;
int32_t t1532 = checked_index(t1531, v18990.len, 590);
int32_t t1533 = ((int32_t *)v18990.data)[t1532];
bool t1534 = t1533 != ((int32_t)2LL);
t1530 = t1534; }
if (t1530) {
return ((int32_t)-1LL);
} else {
}
int32_t t1535 = v19300;
int32_t t1536 = checked_index(t1535, v19017.len, 592);
int32_t t1537 = v19286;
((int32_t *)v19017.data)[t1536] = t1537;
int32_t t1538 = v19286;
int32_t t1539 = add_i32(t1538, ((int32_t)1LL), 593);
v19286 = t1539;
int32_t t1540 = v19300;
int32_t t1541 = add_i32(t1540, ((int32_t)1LL), 594);
int32_t t1542 = checked_index(t1541, v19017.len, 594);
((int32_t *)v19017.data)[t1542] = ((int32_t)-1LL);
int32_t t1543 = v19300;
int32_t t1544 = add_i32(t1543, ((int32_t)2LL), 595);
int32_t t1545 = checked_index(t1544, v19017.len, 595);
((int32_t *)v19017.data)[t1545] = ((int32_t)-1LL);
int32_t t1546 = v19006;
bool t1547 = t1546 != ((int32_t)2LL);
bool t1548 = t1547;
if (!t1548) {
int32_t t1549 = v19286;
int32_t t1550 = checked_index(t1549, v18990.len, 596);
int32_t t1551 = ((int32_t *)v18990.data)[t1550];
bool t1552 = t1551 == ((int32_t)4LL);
t1548 = t1552; }
if (t1548) {
int32_t t1553 = checked_index(((int32_t)0LL), v19017.len, 597);
int32_t t1554 = v19286;
((int32_t *)v19017.data)[t1553] = t1554;
int32_t t1555 = v19006;
bool t1556 = t1555 != ((int32_t)2LL);
bool t1557 = t1556;
if (t1557) {
int32_t t1558 = v19286;
int32_t t1559 = checked_index(t1558, v18990.len, 598);
int32_t t1560 = ((int32_t *)v18990.data)[t1559];
bool t1561 = t1560 != ((int32_t)8LL);
t1557 = t1561; }
if (t1557) {
return ((int32_t)-8LL);
} else {
}
int32_t t1562 = v19286;
int32_t t1563 = add_i32(t1562, ((int32_t)1LL), 600);
v19286 = t1563;
int32_t t1564 = v19300;
int32_t t1565 = add_i32(t1564, ((int32_t)1LL), 601);
int32_t t1566 = checked_index(t1565, v19017.len, 601);
int32_t t1567 = v19286;
((int32_t *)v19017.data)[t1566] = t1567;
int32_t t1568 = v19006;
bool t1569 = t1568 == ((int32_t)0LL);
bool t1570 = t1569;
if (t1570) {
int32_t t1571 = v19286;
int32_t t1572 = checked_index(t1571, v18990.len, 602);
int32_t t1573 = ((int32_t *)v18990.data)[t1572];
bool t1574 = t1573 == ((int32_t)11LL);
t1570 = t1574; }
if (t1570) {
int32_t t1575 = v19286;
int32_t t1576 = add_i32(t1575, ((int32_t)1LL), 603);
v19286 = t1576;
int32_t t1577 = v19286;
int32_t t1578 = checked_index(t1577, v18990.len, 604);
int32_t t1579 = ((int32_t *)v18990.data)[t1578];
bool t1580 = t1579 == ((int32_t)3LL);
if (t1580) {
int32_t t1581 = v19286;
int32_t t1582 = add_i32(t1581, ((int32_t)1LL), 605);
v19286 = t1582;
} else {
}
} else {
}
int32_t t1583 = checked_index(((int32_t)0LL), v19017.len, 606);
int32_t t1584 = v19286;
((int32_t *)v19017.data)[t1583] = t1584;
int32_t t1585 = v19286;
int32_t t1586 = checked_index(t1585, v18990.len, 607);
int32_t t1587 = ((int32_t *)v18990.data)[t1586];
bool t1588 = t1587 != ((int32_t)1LL);
bool t1589 = t1588;
if (t1589) {
int32_t t1590 = v19286;
int32_t t1591 = checked_index(t1590, v18990.len, 607);
int32_t t1592 = ((int32_t *)v18990.data)[t1591];
bool t1593 = t1592 != ((int32_t)2LL);
t1589 = t1593; }
if (t1589) {
return ((int32_t)-1LL);
} else {
}
int32_t t1594 = v19286;
int32_t t1595 = checked_index(t1594, v18990.len, 609);
int32_t t1596 = ((int32_t *)v18990.data)[t1595];
bool t1597 = t1596 == ((int32_t)2LL);
bool v19925 = t1597;
int32_t t1598 = v19286;
int32_t t1599 = add_i32(t1598, ((int32_t)1LL), 610);
v19286 = t1599;
int32_t t1600 = v19006;
bool t1601 = t1600 == ((int32_t)0LL);
bool t1602 = t1601;
if (t1602) {
bool t1603 = v19925;
t1602 = t1603; }
bool t1604 = t1602;
if (t1604) {
int32_t t1605 = v19286;
int32_t t1606 = checked_index(t1605, v18990.len, 611);
int32_t t1607 = ((int32_t *)v18990.data)[t1606];
bool t1608 = t1607 == ((int32_t)14LL);
t1604 = t1608; }
if (t1604) {
int32_t t1609 = v19286;
int32_t t1610 = add_i32(t1609, ((int32_t)1LL), 612);
v19286 = t1610;
int32_t t1611 = checked_index(((int32_t)0LL), v19017.len, 613);
int32_t t1612 = v19286;
((int32_t *)v19017.data)[t1611] = t1612;
int32_t t1613 = v19286;
int32_t t1614 = checked_index(t1613, v18990.len, 614);
int32_t t1615 = ((int32_t *)v18990.data)[t1614];
bool t1616 = t1615 != ((int32_t)1LL);
bool t1617 = t1616;
if (t1617) {
int32_t t1618 = v19286;
int32_t t1619 = checked_index(t1618, v18990.len, 614);
int32_t t1620 = ((int32_t *)v18990.data)[t1619];
bool t1621 = t1620 != ((int32_t)2LL);
t1617 = t1621; }
if (t1617) {
return ((int32_t)-1LL);
} else {
}
int32_t t1622 = v19286;
int32_t t1623 = add_i32(t1622, ((int32_t)1LL), 616);
v19286 = t1623;
int32_t t1624 = checked_index(((int32_t)0LL), v19017.len, 617);
int32_t t1625 = v19286;
((int32_t *)v19017.data)[t1624] = t1625;
int32_t t1626 = v19286;
int32_t t1627 = checked_index(t1626, v18990.len, 618);
int32_t t1628 = ((int32_t *)v18990.data)[t1627];
bool t1629 = t1628 != ((int32_t)15LL);
if (t1629) {
return ((int32_t)-15LL);
} else {
}
int32_t t1630 = v19286;
int32_t t1631 = add_i32(t1630, ((int32_t)1LL), 620);
v19286 = t1631;
} else {
}
int32_t t1632 = v19006;
bool t1633 = t1632 == ((int32_t)0LL);
bool t1634 = t1633;
if (t1634) {
int32_t t1635 = v19286;
int32_t t1636 = checked_index(t1635, v18990.len, 621);
int32_t t1637 = ((int32_t *)v18990.data)[t1636];
bool t1638 = t1637 == ((int32_t)12LL);
t1634 = t1638; }
if (t1634) {
int32_t t1639 = v19286;
int32_t t1640 = add_i32(t1639, ((int32_t)1LL), 622);
v19286 = t1640;
int32_t t1641 = checked_index(((int32_t)0LL), v19017.len, 623);
int32_t t1642 = v19286;
((int32_t *)v19017.data)[t1641] = t1642;
int32_t t1643 = v19286;
int32_t t1644 = checked_index(t1643, v18990.len, 624);
int32_t t1645 = ((int32_t *)v18990.data)[t1644];
bool t1646 = t1645 != ((int32_t)13LL);
if (t1646) {
return ((int32_t)-13LL);
} else {
}
int32_t t1647 = v19286;
int32_t t1648 = add_i32(t1647, ((int32_t)1LL), 626);
v19286 = t1648;
} else {
}
int32_t t1649 = v19300;
int32_t t1650 = add_i32(t1649, ((int32_t)2LL), 627);
int32_t t1651 = checked_index(t1650, v19017.len, 627);
int32_t t1652 = v19286;
((int32_t *)v19017.data)[t1651] = t1652;
int32_t t1653 = v19006;
bool t1654 = t1653 == ((int32_t)2LL);
if (t1654) {
int32_t t1655 = checked_index(((int32_t)0LL), v19017.len, 629);
int32_t t1656 = v19286;
((int32_t *)v19017.data)[t1655] = t1656;
int32_t t1657 = v19286;
int32_t t1658 = checked_index(t1657, v18990.len, 630);
int32_t t1659 = ((int32_t *)v18990.data)[t1658];
bool t1660 = t1659 != ((int32_t)5LL);
if (t1660) {
return ((int32_t)-5LL);
} else {
}
int32_t t1661 = v19286;
int32_t t1662 = add_i32(t1661, ((int32_t)1LL), 632);
v19286 = t1662;
} else {
}
} else {
}
int32_t t1663 = v19300;
int32_t t1664 = add_i32(t1663, ((int32_t)3LL), 633);
v19300 = t1664;
int32_t t1665 = v19286;
int32_t t1666 = checked_index(t1665, v18990.len, 634);
int32_t t1667 = ((int32_t *)v18990.data)[t1666];
bool t1668 = t1667 != ((int32_t)9LL);
bool t1669 = t1668;
if (t1669) {
int32_t t1670 = v19006;
bool t1671 = t1670 != ((int32_t)0LL);
bool t1672 = t1671;
if (t1672) {
int32_t t1673 = v19286;
int32_t t1674 = checked_index(t1673, v18990.len, 634);
int32_t t1675 = ((int32_t *)v18990.data)[t1674];
bool t1676 = t1675 == ((int32_t)10LL);
t1672 = t1676; }
bool t1677 = !(t1672);
t1669 = t1677; }
if (t1669) {
break;
} else {
}
int32_t t1678 = v19286;
int32_t t1679 = add_i32(t1678, ((int32_t)1LL), 636);
v19286 = t1679;
int32_t t1680 = v19006;
bool t1681 = t1680 != ((int32_t)0LL);
bool t1682 = t1681;
if (t1682) {
int32_t t1683 = v19286;
int32_t t1684 = checked_index(t1683, v18990.len, 637);
int32_t t1685 = ((int32_t *)v18990.data)[t1684];
bool t1686 = t1685 == ((int32_t)10LL);
t1682 = t1686; }
if (t1682) {
int32_t t1687 = v19286;
int32_t t1688 = add_i32(t1687, ((int32_t)1LL), 638);
v19286 = t1688;
} else {
}
}
int32_t t1689 = checked_index(((int32_t)0LL), v19017.len, 639);
int32_t t1690 = v19286;
((int32_t *)v19017.data)[t1689] = t1690;
int32_t t1691 = v19286;
int32_t t1692 = checked_index(t1691, v18990.len, 640);
int32_t t1693 = ((int32_t *)v18990.data)[t1692];
int32_t t1694 = v19066;
bool t1695 = t1693 != t1694;
if (t1695) {
int32_t t1696 = v19066;
int32_t t1697 = sub_i32(0, t1696, 641);
return t1697;
} else {
}
int32_t t1698 = v19286;
int32_t t1699 = add_i32(t1698, ((int32_t)1LL), 642);
v19286 = t1699;
int32_t t1700 = v19006;
bool t1701 = t1700 == ((int32_t)0LL);
bool t1702 = t1701;
if (t1702) {
int32_t t1703 = v19286;
int32_t t1704 = checked_index(t1703, v18990.len, 643);
int32_t t1705 = ((int32_t *)v18990.data)[t1704];
bool t1706 = t1705 == ((int32_t)8LL);
t1702 = t1706; }
if (t1702) {
int32_t t1707 = v19286;
int32_t t1708 = add_i32(t1707, ((int32_t)1LL), 644);
v19286 = t1708;
int32_t t1709 = checked_index(((int32_t)0LL), v19017.len, 645);
int32_t t1710 = v19286;
((int32_t *)v19017.data)[t1709] = t1710;
int32_t t1711 = v19286;
int32_t t1712 = checked_index(t1711, v18990.len, 646);
int32_t t1713 = ((int32_t *)v18990.data)[t1712];
bool t1714 = t1713 != ((int32_t)1LL);
bool t1715 = t1714;
if (t1715) {
int32_t t1716 = v19286;
int32_t t1717 = checked_index(t1716, v18990.len, 646);
int32_t t1718 = ((int32_t *)v18990.data)[t1717];
bool t1719 = t1718 != ((int32_t)2LL);
t1715 = t1719; }
if (t1715) {
return ((int32_t)-1LL);
} else {
}
int32_t t1720 = checked_index(((int32_t)1LL), v19017.len, 648);
int32_t t1721 = v19286;
((int32_t *)v19017.data)[t1720] = t1721;
int32_t t1722 = v19286;
int32_t t1723 = add_i32(t1722, ((int32_t)1LL), 649);
v19286 = t1723;
} else {
}
int32_t t1724 = checked_index(((int32_t)0LL), v19017.len, 650);
int32_t t1725 = v19286;
((int32_t *)v19017.data)[t1724] = t1725;
int32_t t1726 = v19300;
return t1726;
}
int32_t bfcore_api(Array v21215, Array v21225, Array v21240) {
int32_t v21272 = ((int32_t)0LL);
int32_t v21286 = ((int32_t)0LL);
int32_t v21300 = ((int32_t)0LL);
for (;;) {
int32_t t1727 = v21272;
int32_t t1728 = v21225.len;
bool t1729 = t1727 < t1728;
if (!(t1729)) break;
int32_t t1730 = v21272;
int32_t t1731 = checked_index(t1730, v21225.len, 660);
int32_t t1732 = ((int32_t *)v21225.data)[t1731];
int32_t v21354 = t1732;
int32_t t1733 = v21272;
int32_t t1734 = add_i32(t1733, ((int32_t)1LL), 661);
int32_t t1735 = checked_index(t1734, v21225.len, 661);
int32_t t1736 = ((int32_t *)v21225.data)[t1735];
int32_t v21379 = t1736;
int32_t t1737 = v21354;
int32_t t1738 = bf_text_octet(v21215, t1737, 662);
int32_t v21408 = t1738;
{
int32_t t1740 = v21408;
bool t1741 = t1740 == ((int32_t)123LL);
if (t1741) {
int32_t t1742 = v21300;
int32_t t1743 = add_i32(t1742, ((int32_t)1LL), 664);
v21300 = t1743;
goto bf_join_1739; } }
{
int32_t t1744 = v21408;
bool t1745 = t1744 == ((int32_t)125LL);
if (t1745) {
int32_t t1746 = v21300;
int32_t t1747 = sub_i32(t1746, ((int32_t)1LL), 666);
v21300 = t1747;
goto bf_join_1739; } }
{
} bf_join_1739: ;
int32_t v21531 = ((int32_t)0LL);
int32_t t1748 = v21300;
bool t1749 = t1748 == ((int32_t)0LL);
if (t1749) {
{
int32_t t1751 = v21408;
bool t1752 = t1751 == ((int32_t)102LL);
bool t1753 = t1752;
if (t1753) {
int32_t t1754 = v21379;
int32_t t1755 = v21354;
int32_t t1756 = add_i32(t1755, ((int32_t)2LL), 669);
bool t1757 = t1754 == t1756;
t1753 = t1757; }
bool t1758 = t1753;
if (t1758) {
int32_t t1759 = v21354;
int32_t t1760 = add_i32(t1759, ((int32_t)1LL), 669);
int32_t t1761 = bf_text_octet(v21215, t1760, 669);
bool t1762 = t1761 == ((int32_t)110LL);
t1758 = t1762; }
if (t1758) {
v21531 = ((int32_t)1LL);
goto bf_join_1750; } }
{
int32_t t1763 = v21408;
bool t1764 = t1763 == ((int32_t)115LL);
bool t1765 = t1764;
if (t1765) {
int32_t t1766 = v21379;
int32_t t1767 = v21354;
int32_t t1768 = add_i32(t1767, ((int32_t)6LL), 671);
bool t1769 = t1766 == t1768;
t1765 = t1769; }
bool t1770 = t1765;
if (t1770) {
int32_t t1771 = v21354;
int32_t t1772 = add_i32(t1771, ((int32_t)1LL), 671);
int32_t t1773 = bf_text_octet(v21215, t1772, 671);
bool t1774 = t1773 == ((int32_t)116LL);
t1770 = t1774; }
bool t1775 = t1770;
if (t1775) {
int32_t t1776 = v21354;
int32_t t1777 = add_i32(t1776, ((int32_t)2LL), 671);
int32_t t1778 = bf_text_octet(v21215, t1777, 671);
bool t1779 = t1778 == ((int32_t)114LL);
t1775 = t1779; }
bool t1780 = t1775;
if (t1780) {
int32_t t1781 = v21354;
int32_t t1782 = add_i32(t1781, ((int32_t)3LL), 671);
int32_t t1783 = bf_text_octet(v21215, t1782, 671);
bool t1784 = t1783 == ((int32_t)117LL);
t1780 = t1784; }
bool t1785 = t1780;
if (t1785) {
int32_t t1786 = v21354;
int32_t t1787 = add_i32(t1786, ((int32_t)4LL), 671);
int32_t t1788 = bf_text_octet(v21215, t1787, 671);
bool t1789 = t1788 == ((int32_t)99LL);
t1785 = t1789; }
bool t1790 = t1785;
if (t1790) {
int32_t t1791 = v21354;
int32_t t1792 = add_i32(t1791, ((int32_t)5LL), 671);
int32_t t1793 = bf_text_octet(v21215, t1792, 671);
bool t1794 = t1793 == ((int32_t)116LL);
t1790 = t1794; }
if (t1790) {
v21531 = ((int32_t)2LL);
goto bf_join_1750; } }
{
int32_t t1795 = v21408;
bool t1796 = t1795 == ((int32_t)101LL);
bool t1797 = t1796;
if (t1797) {
int32_t t1798 = v21379;
int32_t t1799 = v21354;
int32_t t1800 = add_i32(t1799, ((int32_t)4LL), 673);
bool t1801 = t1798 == t1800;
t1797 = t1801; }
bool t1802 = t1797;
if (t1802) {
int32_t t1803 = v21354;
int32_t t1804 = add_i32(t1803, ((int32_t)1LL), 673);
int32_t t1805 = bf_text_octet(v21215, t1804, 673);
bool t1806 = t1805 == ((int32_t)110LL);
t1802 = t1806; }
bool t1807 = t1802;
if (t1807) {
int32_t t1808 = v21354;
int32_t t1809 = add_i32(t1808, ((int32_t)2LL), 673);
int32_t t1810 = bf_text_octet(v21215, t1809, 673);
bool t1811 = t1810 == ((int32_t)117LL);
t1807 = t1811; }
bool t1812 = t1807;
if (t1812) {
int32_t t1813 = v21354;
int32_t t1814 = add_i32(t1813, ((int32_t)3LL), 673);
int32_t t1815 = bf_text_octet(v21215, t1814, 673);
bool t1816 = t1815 == ((int32_t)109LL);
t1812 = t1816; }
if (t1812) {
v21531 = ((int32_t)3LL);
goto bf_join_1750; } }
{
} bf_join_1750: ;
} else {
}
int32_t t1817 = v21531;
bool t1818 = t1817 != ((int32_t)0LL);
if (t1818) {
int32_t t1819 = v21379;
int32_t v22058 = t1819;
int32_t t1820 = v21272;
int32_t t1821 = add_i32(t1820, ((int32_t)2LL), 677);
int32_t v22082 = t1821;
for (;;) {
int32_t t1822 = v22082;
int32_t t1823 = v21225.len;
bool t1824 = t1822 < t1823;
if (!(t1824)) break;
int32_t t1825 = v22082;
int32_t t1826 = checked_index(t1825, v21225.len, 679);
int32_t t1827 = ((int32_t *)v21225.data)[t1826];
int32_t v22151 = t1827;
int32_t t1828 = v22082;
int32_t t1829 = add_i32(t1828, ((int32_t)1LL), 680);
int32_t t1830 = checked_index(t1829, v21225.len, 680);
int32_t t1831 = ((int32_t *)v21225.data)[t1830];
int32_t v22185 = t1831;
int32_t t1832 = v22151;
int32_t t1833 = bf_text_octet(v21215, t1832, 681);
bool t1834 = t1833 == ((int32_t)123LL);
if (t1834) {
break;
} else {
}
int32_t t1835 = v22151;
int32_t t1836 = bf_text_octet(v21215, t1835, 683);
bool t1837 = t1836 == ((int32_t)58LL);
bool t1838 = t1837;
if (t1838) {
int32_t t1839 = v22185;
int32_t t1840 = v22151;
int32_t t1841 = add_i32(t1840, ((int32_t)1LL), 683);
bool t1842 = t1839 == t1841;
t1838 = t1842; }
if (t1838) {
int32_t t1843 = v22185;
int32_t v22352 = t1843;
for (;;) {
int32_t t1844 = v22352;
int32_t t1845 = bf_text_length(v21215, 685);
bool t1846 = t1844 < t1845;
bool t1847 = t1846;
if (t1847) {
int32_t t1848 = v22352;
int32_t t1849 = bf_text_octet(v21215, t1848, 685);
bool t1850 = t1849 == ((int32_t)32LL);
bool t1851 = t1850;
if (!t1851) {
int32_t t1852 = v22352;
int32_t t1853 = bf_text_octet(v21215, t1852, 685);
bool t1854 = t1853 == ((int32_t)9LL);
t1851 = t1854; }
t1847 = t1851; }
if (!(t1847)) break;
int32_t t1855 = v22352;
int32_t t1856 = add_i32(t1855, ((int32_t)1LL), 686);
v22352 = t1856;
}
int32_t t1857 = v22352;
int32_t t1858 = bf_text_length(v21215, 687);
bool t1859 = t1857 == t1858;
bool t1860 = t1859;
if (!t1860) {
int32_t t1861 = v22352;
int32_t t1862 = bf_text_octet(v21215, t1861, 687);
bool t1863 = t1862 == ((int32_t)10LL);
t1860 = t1863; }
bool t1864 = t1860;
if (!t1864) {
int32_t t1865 = v22352;
int32_t t1866 = bf_text_octet(v21215, t1865, 687);
bool t1867 = t1866 == ((int32_t)13LL);
t1864 = t1867; }
bool t1868 = t1864;
if (!t1868) {
int32_t t1869 = v22352;
int32_t t1870 = bf_text_octet(v21215, t1869, 687);
bool t1871 = t1870 == ((int32_t)47LL);
t1868 = t1871; }
if (t1868) {
break;
} else {
}
} else {
}
int32_t t1872 = v22185;
v22058 = t1872;
int32_t t1873 = v22082;
int32_t t1874 = add_i32(t1873, ((int32_t)2LL), 690);
v22082 = t1874;
}
int32_t t1875 = v21286;
int32_t t1876 = checked_index(t1875, v21240.len, 691);
int32_t t1877 = v21531;
((int32_t *)v21240.data)[t1876] = t1877;
int32_t t1878 = v21286;
int32_t t1879 = add_i32(t1878, ((int32_t)1LL), 692);
int32_t t1880 = checked_index(t1879, v21240.len, 692);
int32_t t1881 = v21354;
((int32_t *)v21240.data)[t1880] = t1881;
int32_t t1882 = v21286;
int32_t t1883 = add_i32(t1882, ((int32_t)2LL), 693);
int32_t t1884 = checked_index(t1883, v21240.len, 693);
int32_t t1885 = v22058;
((int32_t *)v21240.data)[t1884] = t1885;
int32_t t1886 = v21286;
int32_t t1887 = add_i32(t1886, ((int32_t)3LL), 694);
v21286 = t1887;
} else {
}
int32_t t1888 = v21272;
int32_t t1889 = add_i32(t1888, ((int32_t)2LL), 695);
v21272 = t1889;
}
int32_t t1890 = v21286;
return t1890;
}
int32_t bfcore_binding(Array v23191, int32_t v23207, Array v23223) {
int32_t t1891 = checked_index(((int32_t)0LL), v23223.len, 704);
((int32_t *)v23223.data)[t1891] = ((int32_t)0LL);
int32_t t1892 = checked_index(((int32_t)1LL), v23223.len, 705);
((int32_t *)v23223.data)[t1892] = ((int32_t)0LL);
int32_t t1893 = checked_index(((int32_t)2LL), v23223.len, 706);
((int32_t *)v23223.data)[t1893] = ((int32_t)0LL);
int32_t t1894 = checked_index(((int32_t)3LL), v23223.len, 707);
((int32_t *)v23223.data)[t1894] = ((int32_t)0LL);
int32_t t1895 = checked_index(((int32_t)0LL), v23191.len, 708);
int32_t t1896 = ((int32_t *)v23191.data)[t1895];
bool t1897 = t1896 != ((int32_t)1LL);
bool t1898 = t1897;
if (t1898) {
int32_t t1899 = checked_index(((int32_t)0LL), v23191.len, 708);
int32_t t1900 = ((int32_t *)v23191.data)[t1899];
bool t1901 = t1900 != ((int32_t)2LL);
t1898 = t1901; }
if (t1898) {
return ((int32_t)-1LL);
} else {
}
int32_t v23375 = ((int32_t)1LL);
bool v23389 = false;
int32_t t1902 = v23375;
int32_t t1903 = checked_index(t1902, v23191.len, 712);
int32_t t1904 = ((int32_t *)v23191.data)[t1903];
bool t1905 = t1904 == ((int32_t)8LL);
if (t1905) {
int32_t t1906 = v23375;
int32_t t1907 = add_i32(t1906, ((int32_t)1LL), 713);
v23375 = t1907;
int32_t t1908 = checked_index(((int32_t)1LL), v23223.len, 714);
int32_t t1909 = v23375;
((int32_t *)v23223.data)[t1908] = t1909;
int32_t t1910 = v23375;
int32_t t1911 = checked_index(t1910, v23191.len, 715);
int32_t t1912 = ((int32_t *)v23191.data)[t1911];
bool t1913 = t1912 == ((int32_t)11LL);
if (t1913) {
int32_t t1914 = v23375;
int32_t t1915 = add_i32(t1914, ((int32_t)1LL), 716);
v23375 = t1915;
int32_t t1916 = v23375;
int32_t t1917 = checked_index(t1916, v23191.len, 717);
int32_t t1918 = ((int32_t *)v23191.data)[t1917];
bool t1919 = t1918 == ((int32_t)3LL);
if (t1919) {
int32_t t1920 = v23375;
int32_t t1921 = add_i32(t1920, ((int32_t)1LL), 718);
v23375 = t1921;
} else {
}
} else {
}
int32_t t1922 = checked_index(((int32_t)0LL), v23223.len, 719);
int32_t t1923 = v23375;
((int32_t *)v23223.data)[t1922] = t1923;
int32_t t1924 = v23375;
int32_t t1925 = checked_index(t1924, v23191.len, 720);
int32_t t1926 = ((int32_t *)v23191.data)[t1925];
bool t1927 = t1926 != ((int32_t)1LL);
bool t1928 = t1927;
if (t1928) {
int32_t t1929 = v23375;
int32_t t1930 = checked_index(t1929, v23191.len, 720);
int32_t t1931 = ((int32_t *)v23191.data)[t1930];
bool t1932 = t1931 != ((int32_t)2LL);
t1928 = t1932; }
if (t1928) {
return ((int32_t)-1LL);
} else {
}
int32_t t1933 = v23375;
int32_t t1934 = checked_index(t1933, v23191.len, 722);
int32_t t1935 = ((int32_t *)v23191.data)[t1934];
bool t1936 = t1935 == ((int32_t)2LL);
bool v23659 = t1936;
int32_t t1937 = v23375;
int32_t t1938 = add_i32(t1937, ((int32_t)1LL), 723);
v23375 = t1938;
bool t1939 = v23659;
bool t1940 = t1939;
if (t1940) {
int32_t t1941 = v23375;
int32_t t1942 = checked_index(t1941, v23191.len, 724);
int32_t t1943 = ((int32_t *)v23191.data)[t1942];
bool t1944 = t1943 == ((int32_t)14LL);
t1940 = t1944; }
if (t1940) {
int32_t t1945 = v23375;
int32_t t1946 = add_i32(t1945, ((int32_t)1LL), 725);
v23375 = t1946;
int32_t t1947 = checked_index(((int32_t)0LL), v23223.len, 726);
int32_t t1948 = v23375;
((int32_t *)v23223.data)[t1947] = t1948;
int32_t t1949 = v23375;
int32_t t1950 = checked_index(t1949, v23191.len, 727);
int32_t t1951 = ((int32_t *)v23191.data)[t1950];
bool t1952 = t1951 != ((int32_t)1LL);
bool t1953 = t1952;
if (t1953) {
int32_t t1954 = v23375;
int32_t t1955 = checked_index(t1954, v23191.len, 727);
int32_t t1956 = ((int32_t *)v23191.data)[t1955];
bool t1957 = t1956 != ((int32_t)2LL);
t1953 = t1957; }
if (t1953) {
return ((int32_t)-1LL);
} else {
}
int32_t t1958 = v23375;
int32_t t1959 = add_i32(t1958, ((int32_t)1LL), 729);
v23375 = t1959;
int32_t t1960 = checked_index(((int32_t)0LL), v23223.len, 730);
int32_t t1961 = v23375;
((int32_t *)v23223.data)[t1960] = t1961;
int32_t t1962 = v23375;
int32_t t1963 = checked_index(t1962, v23191.len, 731);
int32_t t1964 = ((int32_t *)v23191.data)[t1963];
bool t1965 = t1964 == ((int32_t)19LL);
v23389 = t1965;
bool t1966 = v23389;
bool t1967 = !(t1966);
bool t1968 = t1967;
if (t1968) {
int32_t t1969 = v23375;
int32_t t1970 = checked_index(t1969, v23191.len, 732);
int32_t t1971 = ((int32_t *)v23191.data)[t1970];
bool t1972 = t1971 != ((int32_t)15LL);
t1968 = t1972; }
if (t1968) {
return ((int32_t)-15LL);
} else {
}
int32_t t1973 = v23375;
int32_t t1974 = add_i32(t1973, ((int32_t)1LL), 734);
v23375 = t1974;
} else {
}
bool t1975 = v23389;
bool t1976 = !(t1975);
bool t1977 = t1976;
if (t1977) {
int32_t t1978 = v23375;
int32_t t1979 = checked_index(t1978, v23191.len, 735);
int32_t t1980 = ((int32_t *)v23191.data)[t1979];
bool t1981 = t1980 == ((int32_t)12LL);
t1977 = t1981; }
if (t1977) {
int32_t t1982 = v23375;
int32_t t1983 = add_i32(t1982, ((int32_t)1LL), 736);
v23375 = t1983;
int32_t t1984 = checked_index(((int32_t)0LL), v23223.len, 737);
int32_t t1985 = v23375;
((int32_t *)v23223.data)[t1984] = t1985;
int32_t t1986 = v23375;
int32_t t1987 = checked_index(t1986, v23191.len, 738);
int32_t t1988 = ((int32_t *)v23191.data)[t1987];
bool t1989 = t1988 != ((int32_t)13LL);
if (t1989) {
return ((int32_t)-13LL);
} else {
}
int32_t t1990 = v23375;
int32_t t1991 = add_i32(t1990, ((int32_t)1LL), 740);
v23375 = t1991;
} else {
}
int32_t t1992 = checked_index(((int32_t)2LL), v23223.len, 741);
int32_t t1993 = v23375;
((int32_t *)v23223.data)[t1992] = t1993;
} else {
}
bool t1994 = v23389;
bool t1995 = !(t1994);
if (t1995) {
int32_t t1996 = checked_index(((int32_t)0LL), v23223.len, 743);
int32_t t1997 = v23375;
((int32_t *)v23223.data)[t1996] = t1997;
int32_t t1998 = v23375;
int32_t t1999 = checked_index(t1998, v23191.len, 744);
int32_t t2000 = ((int32_t *)v23191.data)[t1999];
bool t2001 = t2000 != ((int32_t)17LL);
if (t2001) {
return ((int32_t)-17LL);
} else {
}
int32_t t2002 = v23375;
int32_t t2003 = add_i32(t2002, ((int32_t)1LL), 746);
v23375 = t2003;
} else {
}
int32_t t2004 = v23375;
int32_t t2005 = checked_index(t2004, v23191.len, 747);
int32_t t2006 = ((int32_t *)v23191.data)[t2005];
bool t2007 = t2006 == ((int32_t)18LL);
if (t2007) {
int32_t t2008 = checked_index(((int32_t)0LL), v23223.len, 748);
int32_t t2009 = v23375;
((int32_t *)v23223.data)[t2008] = t2009;
int32_t t2010 = v23207;
bool t2011 = t2010 == ((int32_t)0LL);
bool t2012 = t2011;
if (!t2012) {
int32_t t2013 = checked_index(((int32_t)1LL), v23223.len, 749);
int32_t t2014 = ((int32_t *)v23223.data)[t2013];
bool t2015 = t2014 != ((int32_t)0LL);
t2012 = t2015; }
if (t2012) {
return ((int32_t)-18LL);
} else {
}
int32_t t2016 = checked_index(((int32_t)3LL), v23223.len, 751);
((int32_t *)v23223.data)[t2016] = ((int32_t)1LL);
int32_t t2017 = v23375;
int32_t t2018 = add_i32(t2017, ((int32_t)1LL), 752);
v23375 = t2018;
} else {
}
int32_t t2019 = v23375;
return t2019;
}
int32_t bfcore_body_step(int32_t v24839, int32_t v24847, int32_t v24855, Array v24863) {
int32_t t2020 = checked_index(((int32_t)0LL), v24863.len, 761);
int32_t t2021 = ((int32_t *)v24863.data)[t2020];
int32_t v24896 = t2021;
int32_t t2022 = checked_index(((int32_t)2LL), v24863.len, 762);
((int32_t *)v24863.data)[t2022] = ((int32_t)0LL);
int32_t t2023 = v24896;
bool t2024 = t2023 == ((int32_t)0LL);
if (t2024) {
int32_t t2025 = v24839;
bool t2026 = t2025 != ((int32_t)6LL);
if (t2026) {
return ((int32_t)-6LL);
} else {
}
int32_t t2027 = checked_index(((int32_t)0LL), v24863.len, 766);
((int32_t *)v24863.data)[t2027] = ((int32_t)1LL);
int32_t t2028 = checked_index(((int32_t)2LL), v24863.len, 767);
((int32_t *)v24863.data)[t2028] = ((int32_t)1LL);
return ((int32_t)1LL);
} else {
}
int32_t t2029 = v24896;
bool t2030 = t2029 == ((int32_t)3LL);
if (t2030) {
int32_t t2031 = checked_index(((int32_t)0LL), v24863.len, 770);
((int32_t *)v24863.data)[t2031] = ((int32_t)2LL);
int32_t t2032 = v24839;
bool t2033 = t2032 == ((int32_t)38LL);
if (t2033) {
int32_t t2034 = checked_index(((int32_t)2LL), v24863.len, 772);
((int32_t *)v24863.data)[t2034] = ((int32_t)1LL);
return ((int32_t)18LL);
} else {
}
return ((int32_t)19LL);
} else {
}
int32_t t2035 = v24896;
bool t2036 = t2035 == ((int32_t)4LL);
if (t2036) {
int32_t t2037 = checked_index(((int32_t)0LL), v24863.len, 776);
((int32_t *)v24863.data)[t2037] = ((int32_t)1LL);
int32_t t2038 = checked_index(((int32_t)2LL), v24863.len, 777);
((int32_t *)v24863.data)[t2038] = ((int32_t)1LL);
int32_t t2039 = v24839;
bool t2040 = t2039 == ((int32_t)39LL);
if (t2040) {
return ((int32_t)20LL);
} else {
}
int32_t t2041 = v24839;
bool t2042 = t2041 == ((int32_t)40LL);
if (t2042) {
return ((int32_t)21LL);
} else {
}
return ((int32_t)-39LL);
} else {
}
int32_t t2043 = v24896;
bool t2044 = t2043 == ((int32_t)11LL);
if (t2044) {
int32_t t2045 = checked_index(((int32_t)1LL), v24863.len, 787);
int32_t t2046 = ((int32_t *)v24863.data)[t2045];
bool t2047 = t2046 == ((int32_t)0LL);
bool t2048 = t2047;
if (t2048) {
int32_t t2049 = v24839;
bool t2050 = t2049 == ((int32_t)33LL);
t2048 = t2050; }
bool t2051 = t2048;
if (!t2051) {
int32_t t2052 = checked_index(((int32_t)1LL), v24863.len, 787);
int32_t t2053 = ((int32_t *)v24863.data)[t2052];
bool t2054 = t2053 != ((int32_t)2LL);
bool t2055 = t2054;
if (t2055) {
int32_t t2056 = v24839;
bool t2057 = t2056 == ((int32_t)46LL);
t2055 = t2057; }
t2051 = t2055; }
if (t2051) {
int32_t t2058 = v24847;
bool t2059 = t2058 != ((int32_t)1LL);
bool t2060 = t2059;
if (t2060) {
int32_t t2061 = v24847;
bool t2062 = t2061 != ((int32_t)2LL);
t2060 = t2062; }
bool t2063 = t2060;
if (t2063) {
int32_t t2064 = v24847;
bool t2065 = t2064 != ((int32_t)34LL);
t2063 = t2065; }
bool t2066 = t2063;
if (t2066) {
int32_t t2067 = v24847;
bool t2068 = t2067 != ((int32_t)35LL);
t2066 = t2068; }
if (t2066) {
return ((int32_t)-1LL);
} else {
}
int32_t t2069 = checked_index(((int32_t)2LL), v24863.len, 790);
((int32_t *)v24863.data)[t2069] = ((int32_t)2LL);
int32_t t2070 = v24839;
bool t2071 = t2070 == ((int32_t)33LL);
if (t2071) {
int32_t t2072 = checked_index(((int32_t)1LL), v24863.len, 792);
((int32_t *)v24863.data)[t2072] = ((int32_t)2LL);
return ((int32_t)42LL);
} else {
}
int32_t t2073 = checked_index(((int32_t)1LL), v24863.len, 794);
((int32_t *)v24863.data)[t2073] = ((int32_t)1LL);
return ((int32_t)43LL);
} else {
}
return ((int32_t)44LL);
} else {
}
int32_t t2074 = v24896;
bool t2075 = t2074 == ((int32_t)8LL);
if (t2075) {
int32_t t2076 = checked_index(((int32_t)2LL), v24863.len, 798);
((int32_t *)v24863.data)[t2076] = ((int32_t)1LL);
int32_t t2077 = v24839;
bool t2078 = t2077 == ((int32_t)4LL);
if (t2078) {
return ((int32_t)31LL);
} else {
}
int32_t t2079 = v24839;
bool t2080 = t2079 == ((int32_t)12LL);
if (t2080) {
return ((int32_t)32LL);
} else {
}
int32_t t2081 = v24839;
bool t2082 = t2081 == ((int32_t)11LL);
bool t2083 = t2082;
if (t2083) {
int32_t t2084 = v24847;
bool t2085 = t2084 == ((int32_t)3LL);
t2083 = t2085; }
if (t2083) {
int32_t t2086 = checked_index(((int32_t)2LL), v24863.len, 804);
((int32_t *)v24863.data)[t2086] = ((int32_t)2LL);
return ((int32_t)34LL);
} else {
}
int32_t t2087 = v24839;
bool t2088 = t2087 == ((int32_t)44LL);
bool t2089 = t2088;
if (!t2089) {
int32_t t2090 = v24839;
bool t2091 = t2090 == ((int32_t)11LL);
t2089 = t2091; }
if (t2089) {
return ((int32_t)33LL);
} else {
}
int32_t t2092 = v24839;
bool t2093 = t2092 == ((int32_t)32LL);
if (t2093) {
int32_t t2094 = v24847;
bool t2095 = t2094 != ((int32_t)33LL);
if (t2095) {
return ((int32_t)-33LL);
} else {
}
int32_t t2096 = v24855;
bool t2097 = t2096 != ((int32_t)1LL);
bool t2098 = t2097;
if (t2098) {
int32_t t2099 = v24855;
bool t2100 = t2099 != ((int32_t)2LL);
t2098 = t2100; }
bool t2101 = t2098;
if (t2101) {
int32_t t2102 = v24855;
bool t2103 = t2102 != ((int32_t)34LL);
t2101 = t2103; }
bool t2104 = t2101;
if (t2104) {
int32_t t2105 = v24855;
bool t2106 = t2105 != ((int32_t)35LL);
t2104 = t2106; }
if (t2104) {
return ((int32_t)-45LL);
} else {
}
int32_t t2107 = checked_index(((int32_t)2LL), v24863.len, 813);
((int32_t *)v24863.data)[t2107] = ((int32_t)3LL);
return ((int32_t)35LL);
} else {
}
int32_t t2108 = v24839;
bool t2109 = t2108 == ((int32_t)1LL);
bool t2110 = t2109;
if (!t2110) {
int32_t t2111 = v24839;
bool t2112 = t2111 == ((int32_t)2LL);
t2110 = t2112; }
bool t2113 = t2110;
if (!t2113) {
int32_t t2114 = v24839;
bool t2115 = t2114 == ((int32_t)34LL);
t2113 = t2115; }
bool t2116 = t2113;
if (!t2116) {
int32_t t2117 = v24839;
bool t2118 = t2117 == ((int32_t)35LL);
t2116 = t2118; }
bool t2119 = t2116;
if (!t2119) {
int32_t t2120 = v24839;
bool t2121 = t2120 == ((int32_t)45LL);
t2119 = t2121; }
if (t2119) {
return ((int32_t)36LL);
} else {
}
int32_t t2122 = checked_index(((int32_t)2LL), v24863.len, 817);
((int32_t *)v24863.data)[t2122] = ((int32_t)0LL);
return ((int32_t)-44LL);
} else {
}
int32_t t2123 = v24896;
bool t2124 = t2123 == ((int32_t)9LL);
if (t2124) {
int32_t t2125 = v24839;
bool t2126 = t2125 == ((int32_t)4LL);
if (t2126) {
int32_t t2127 = checked_index(((int32_t)2LL), v24863.len, 822);
((int32_t *)v24863.data)[t2127] = ((int32_t)1LL);
return ((int32_t)37LL);
} else {
}
int32_t t2128 = v24839;
bool t2129 = t2128 == ((int32_t)12LL);
if (t2129) {
int32_t t2130 = checked_index(((int32_t)2LL), v24863.len, 825);
((int32_t *)v24863.data)[t2130] = ((int32_t)1LL);
return ((int32_t)38LL);
} else {
}
return ((int32_t)39LL);
} else {
}
int32_t t2131 = v24896;
bool t2132 = t2131 == ((int32_t)10LL);
if (t2132) {
int32_t t2133 = v24839;
bool t2134 = t2133 == ((int32_t)39LL);
if (t2134) {
int32_t t2135 = checked_index(((int32_t)2LL), v24863.len, 830);
((int32_t *)v24863.data)[t2135] = ((int32_t)1LL);
return ((int32_t)40LL);
} else {
}
return ((int32_t)41LL);
} else {
}
int32_t t2136 = v24896;
bool t2137 = t2136 == ((int32_t)6LL);
bool t2138 = t2137;
if (!t2138) {
int32_t t2139 = v24896;
bool t2140 = t2139 == ((int32_t)7LL);
t2138 = t2140; }
if (t2138) {
int32_t v26919 = ((int32_t)5LL);
int32_t t2141 = v24896;
bool t2142 = t2141 == ((int32_t)7LL);
if (t2142) {
v26919 = ((int32_t)13LL);
} else {
}
int32_t t2143 = v24839;
int32_t t2144 = v26919;
bool t2145 = t2143 == t2144;
if (t2145) {
int32_t t2146 = checked_index(((int32_t)2LL), v24863.len, 840);
((int32_t *)v24863.data)[t2146] = ((int32_t)1LL);
return ((int32_t)27LL);
} else {
}
int32_t t2147 = v24839;
bool t2148 = t2147 == ((int32_t)9LL);
if (t2148) {
int32_t t2149 = v24847;
int32_t t2150 = v26919;
bool t2151 = t2149 == t2150;
if (t2151) {
int32_t t2152 = checked_index(((int32_t)2LL), v24863.len, 844);
((int32_t *)v24863.data)[t2152] = ((int32_t)2LL);
return ((int32_t)27LL);
} else {
}
int32_t t2153 = checked_index(((int32_t)2LL), v24863.len, 846);
((int32_t *)v24863.data)[t2153] = ((int32_t)1LL);
return ((int32_t)28LL);
} else {
}
int32_t t2154 = v24896;
bool t2155 = t2154 == ((int32_t)7LL);
bool t2156 = t2155;
if (t2156) {
int32_t t2157 = v24839;
bool t2158 = t2157 == ((int32_t)10LL);
t2156 = t2158; }
bool t2159 = t2156;
if (t2159) {
int32_t t2160 = checked_index(((int32_t)1LL), v24863.len, 848);
int32_t t2161 = ((int32_t *)v24863.data)[t2160];
bool t2162 = t2161 == ((int32_t)1LL);
t2159 = t2162; }
if (t2159) {
int32_t t2163 = checked_index(((int32_t)2LL), v24863.len, 849);
((int32_t *)v24863.data)[t2163] = ((int32_t)1LL);
return ((int32_t)29LL);
} else {
}
return ((int32_t)30LL);
} else {
}
int32_t t2164 = v24896;
bool t2165 = t2164 == ((int32_t)5LL);
if (t2165) {
int32_t t2166 = checked_index(((int32_t)0LL), v24863.len, 853);
((int32_t *)v24863.data)[t2166] = ((int32_t)1LL);
int32_t t2167 = v24839;
bool t2168 = t2167 == ((int32_t)41LL);
if (t2168) {
int32_t t2169 = checked_index(((int32_t)2LL), v24863.len, 855);
((int32_t *)v24863.data)[t2169] = ((int32_t)1LL);
return ((int32_t)22LL);
} else {
}
int32_t t2170 = v24839;
bool t2171 = t2170 == ((int32_t)42LL);
if (t2171) {
int32_t t2172 = checked_index(((int32_t)2LL), v24863.len, 858);
((int32_t *)v24863.data)[t2172] = ((int32_t)1LL);
int32_t t2173 = v24847;
bool t2174 = t2173 == ((int32_t)20LL);
if (t2174) {
int32_t t2175 = checked_index(((int32_t)2LL), v24863.len, 860);
((int32_t *)v24863.data)[t2175] = ((int32_t)2LL);
return ((int32_t)22LL);
} else {
}
return ((int32_t)23LL);
} else {
}
int32_t t2176 = v24839;
bool t2177 = t2176 == ((int32_t)43LL);
if (t2177) {
return ((int32_t)24LL);
} else {
}
return ((int32_t)25LL);
} else {
}
int32_t t2178 = v24839;
bool t2179 = t2178 == ((int32_t)7LL);
if (t2179) {
int32_t t2180 = checked_index(((int32_t)2LL), v24863.len, 867);
((int32_t *)v24863.data)[t2180] = ((int32_t)1LL);
return ((int32_t)0LL);
} else {
}
int32_t t2181 = v24839;
bool t2182 = t2181 == ((int32_t)10LL);
if (t2182) {
int32_t t2183 = checked_index(((int32_t)0LL), v24863.len, 870);
((int32_t *)v24863.data)[t2183] = ((int32_t)1LL);
int32_t t2184 = checked_index(((int32_t)2LL), v24863.len, 871);
((int32_t *)v24863.data)[t2184] = ((int32_t)1LL);
return ((int32_t)1LL);
} else {
}
int32_t t2185 = v24896;
bool t2186 = t2185 == ((int32_t)2LL);
if (t2186) {
return ((int32_t)-10LL);
} else {
}
int32_t t2187 = v24839;
bool t2188 = t2187 == ((int32_t)0LL);
if (t2188) {
return ((int32_t)-7LL);
} else {
}
int32_t t2189 = checked_index(((int32_t)2LL), v24863.len, 877);
((int32_t *)v24863.data)[t2189] = ((int32_t)1LL);
int32_t t2190 = v24839;
bool t2191 = t2190 == ((int32_t)20LL);
if (t2191) {
int32_t t2192 = checked_index(((int32_t)1LL), v24863.len, 879);
int32_t t2193 = ((int32_t *)v24863.data)[t2192];
((int32_t *)v24863.data)[t2192] = add_i32(t2193, ((int32_t)1LL), 879);
return ((int32_t)2LL);
} else {
}
int32_t t2194 = v24839;
bool t2195 = t2194 == ((int32_t)21LL);
if (t2195) {
return ((int32_t)3LL);
} else {
}
int32_t t2196 = v24839;
bool t2197 = t2196 == ((int32_t)28LL);
if (t2197) {
return ((int32_t)8LL);
} else {
}
int32_t t2198 = v24839;
bool t2199 = t2198 == ((int32_t)29LL);
if (t2199) {
return ((int32_t)9LL);
} else {
}
int32_t t2200 = v24839;
bool t2201 = t2200 == ((int32_t)30LL);
if (t2201) {
int32_t t2202 = v24847;
bool t2203 = t2202 != ((int32_t)1LL);
bool t2204 = t2203;
if (t2204) {
int32_t t2205 = v24847;
bool t2206 = t2205 != ((int32_t)2LL);
t2204 = t2206; }
bool t2207 = t2204;
if (t2207) {
int32_t t2208 = v24847;
bool t2209 = t2208 != ((int32_t)34LL);
t2207 = t2209; }
bool t2210 = t2207;
if (t2210) {
int32_t t2211 = v24847;
bool t2212 = t2211 != ((int32_t)35LL);
t2210 = t2212; }
if (t2210) {
return ((int32_t)-1LL);
} else {
}
int32_t t2213 = v24855;
bool t2214 = t2213 != ((int32_t)31LL);
if (t2214) {
return ((int32_t)-31LL);
} else {
}
int32_t t2215 = checked_index(((int32_t)0LL), v24863.len, 892);
((int32_t *)v24863.data)[t2215] = ((int32_t)4LL);
int32_t t2216 = checked_index(((int32_t)2LL), v24863.len, 893);
((int32_t *)v24863.data)[t2216] = ((int32_t)3LL);
return ((int32_t)10LL);
} else {
}
int32_t t2217 = checked_index(((int32_t)0LL), v24863.len, 895);
((int32_t *)v24863.data)[t2217] = ((int32_t)2LL);
int32_t t2218 = v24839;
bool t2219 = t2218 == ((int32_t)22LL);
bool t2220 = t2219;
if (!t2220) {
int32_t t2221 = v24839;
bool t2222 = t2221 == ((int32_t)3LL);
t2220 = t2222; }
bool t2223 = t2220;
if (!t2223) {
int32_t t2224 = v24839;
bool t2225 = t2224 == ((int32_t)23LL);
t2223 = t2225; }
if (t2223) {
int32_t t2226 = checked_index(((int32_t)2LL), v24863.len, 897);
((int32_t *)v24863.data)[t2226] = ((int32_t)0LL);
return ((int32_t)4LL);
} else {
}
int32_t t2227 = v24839;
bool t2228 = t2227 == ((int32_t)24LL);
if (t2228) {
int32_t t2229 = v24847;
bool t2230 = t2229 == ((int32_t)7LL);
bool t2231 = t2230;
if (!t2231) {
int32_t t2232 = v24847;
bool t2233 = t2232 == ((int32_t)10LL);
t2231 = t2233; }
if (t2231) {
return ((int32_t)5LL);
} else {
}
return ((int32_t)6LL);
} else {
}
int32_t t2234 = v24839;
bool t2235 = t2234 == ((int32_t)25LL);
bool t2236 = t2235;
if (!t2236) {
int32_t t2237 = v24839;
bool t2238 = t2237 == ((int32_t)26LL);
t2236 = t2238; }
if (t2236) {
return ((int32_t)7LL);
} else {
}
int32_t t2239 = v24839;
bool t2240 = t2239 == ((int32_t)32LL);
bool t2241 = t2240;
if (t2241) {
int32_t t2242 = v24855;
bool t2243 = t2242 == ((int32_t)34LL);
bool t2244 = t2243;
if (!t2244) {
int32_t t2245 = v24855;
bool t2246 = t2245 == ((int32_t)35LL);
t2244 = t2246; }
t2241 = t2244; }
if (t2241) {
int32_t t2247 = v24847;
bool t2248 = t2247 != ((int32_t)33LL);
if (t2248) {
return ((int32_t)-33LL);
} else {
}
int32_t t2249 = checked_index(((int32_t)2LL), v24863.len, 908);
((int32_t *)v24863.data)[t2249] = ((int32_t)3LL);
int32_t t2250 = v24855;
bool t2251 = t2250 == ((int32_t)34LL);
if (t2251) {
return ((int32_t)11LL);
} else {
}
return ((int32_t)12LL);
} else {
}
int32_t t2252 = v24839;
bool t2253 = t2252 == ((int32_t)36LL);
if (t2253) {
int32_t t2254 = v24847;
bool t2255 = t2254 != ((int32_t)4LL);
if (t2255) {
return ((int32_t)-4LL);
} else {
}
int32_t t2256 = checked_index(((int32_t)2LL), v24863.len, 915);
((int32_t *)v24863.data)[t2256] = ((int32_t)2LL);
return ((int32_t)13LL);
} else {
}
int32_t t2257 = v24839;
bool t2258 = t2257 == ((int32_t)1LL);
bool t2259 = t2258;
if (!t2259) {
int32_t t2260 = v24839;
bool t2261 = t2260 == ((int32_t)2LL);
t2259 = t2261; }
bool t2262 = t2259;
if (!t2262) {
int32_t t2263 = v24839;
bool t2264 = t2263 == ((int32_t)34LL);
t2262 = t2264; }
bool t2265 = t2262;
if (!t2265) {
int32_t t2266 = v24839;
bool t2267 = t2266 == ((int32_t)35LL);
t2265 = t2267; }
bool t2268 = t2265;
if (t2268) {
int32_t t2269 = v24847;
bool t2270 = t2269 == ((int32_t)38LL);
t2268 = t2270; }
if (t2268) {
int32_t t2271 = checked_index(((int32_t)2LL), v24863.len, 918);
((int32_t *)v24863.data)[t2271] = ((int32_t)2LL);
return ((int32_t)14LL);
} else {
}
int32_t t2272 = checked_index(((int32_t)0LL), v24863.len, 920);
((int32_t *)v24863.data)[t2272] = ((int32_t)3LL);
int32_t t2273 = checked_index(((int32_t)2LL), v24863.len, 921);
((int32_t *)v24863.data)[t2273] = ((int32_t)0LL);
return ((int32_t)15LL);
}
int32_t bfcore_match_head(Array v29036, int32_t v29047, Array v29059) {
int32_t v29091 = ((int32_t)0LL);
int32_t t2274 = v29047;
bool t2275 = t2274 != ((int32_t)0LL);
if (t2275) {
int32_t t2276 = v29091;
int32_t t2277 = checked_index(t2276, v29036.len, 931);
int32_t t2278 = ((int32_t *)v29036.data)[t2277];
bool t2279 = t2278 == ((int32_t)9LL);
if (t2279) {
int32_t t2280 = v29091;
int32_t t2281 = add_i32(t2280, ((int32_t)1LL), 932);
v29091 = t2281;
} else {
}
int32_t t2282 = v29091;
int32_t t2283 = checked_index(t2282, v29036.len, 933);
int32_t t2284 = ((int32_t *)v29036.data)[t2283];
bool t2285 = t2284 == ((int32_t)10LL);
if (t2285) {
int32_t t2286 = v29091;
int32_t t2287 = add_i32(t2286, ((int32_t)1LL), 934);
v29091 = t2287;
} else {
}
} else {
}
int32_t t2288 = checked_index(((int32_t)0LL), v29059.len, 935);
int32_t t2289 = v29091;
((int32_t *)v29059.data)[t2288] = t2289;
int32_t t2290 = v29091;
int32_t t2291 = checked_index(t2290, v29036.len, 936);
int32_t t2292 = ((int32_t *)v29036.data)[t2291];
bool t2293 = t2292 == ((int32_t)7LL);
if (t2293) {
int32_t t2294 = checked_index(((int32_t)0LL), v29059.len, 937);
int32_t t2295 = ((int32_t *)v29059.data)[t2294];
((int32_t *)v29059.data)[t2294] = add_i32(t2295, ((int32_t)1LL), 937);
return ((int32_t)0LL);
} else {
}
int32_t t2296 = v29091;
int32_t t2297 = checked_index(t2296, v29036.len, 939);
int32_t t2298 = ((int32_t *)v29036.data)[t2297];
bool t2299 = t2298 != ((int32_t)1LL);
bool t2300 = t2299;
if (t2300) {
int32_t t2301 = v29091;
int32_t t2302 = checked_index(t2301, v29036.len, 939);
int32_t t2303 = ((int32_t *)v29036.data)[t2302];
bool t2304 = t2303 != ((int32_t)2LL);
t2300 = t2304; }
if (t2300) {
return ((int32_t)-1LL);
} else {
}
int32_t t2305 = checked_index(((int32_t)1LL), v29059.len, 941);
int32_t t2306 = v29091;
((int32_t *)v29059.data)[t2305] = t2306;
int32_t t2307 = v29091;
int32_t t2308 = add_i32(t2307, ((int32_t)1LL), 942);
v29091 = t2308;
int32_t t2309 = v29091;
int32_t t2310 = checked_index(t2309, v29036.len, 943);
int32_t t2311 = ((int32_t *)v29036.data)[t2310];
bool t2312 = t2311 != ((int32_t)4LL);
if (t2312) {
int32_t t2313 = checked_index(((int32_t)0LL), v29059.len, 944);
int32_t t2314 = v29091;
((int32_t *)v29059.data)[t2313] = t2314;
return ((int32_t)1LL);
} else {
}
int32_t t2315 = v29091;
int32_t t2316 = add_i32(t2315, ((int32_t)1LL), 946);
v29091 = t2316;
int32_t t2317 = checked_index(((int32_t)0LL), v29059.len, 947);
int32_t t2318 = v29091;
((int32_t *)v29059.data)[t2317] = t2318;
int32_t t2319 = v29091;
int32_t t2320 = checked_index(t2319, v29036.len, 948);
int32_t t2321 = ((int32_t *)v29036.data)[t2320];
bool t2322 = t2321 != ((int32_t)1LL);
bool t2323 = t2322;
if (t2323) {
int32_t t2324 = v29091;
int32_t t2325 = checked_index(t2324, v29036.len, 948);
int32_t t2326 = ((int32_t *)v29036.data)[t2325];
bool t2327 = t2326 != ((int32_t)2LL);
t2323 = t2327; }
if (t2323) {
return ((int32_t)-1LL);
} else {
}
int32_t t2328 = checked_index(((int32_t)2LL), v29059.len, 950);
int32_t t2329 = v29091;
((int32_t *)v29059.data)[t2328] = t2329;
int32_t t2330 = v29091;
int32_t t2331 = add_i32(t2330, ((int32_t)1LL), 951);
v29091 = t2331;
int32_t t2332 = checked_index(((int32_t)0LL), v29059.len, 952);
int32_t t2333 = v29091;
((int32_t *)v29059.data)[t2332] = t2333;
int32_t t2334 = v29091;
int32_t t2335 = checked_index(t2334, v29036.len, 953);
int32_t t2336 = ((int32_t *)v29036.data)[t2335];
bool t2337 = t2336 != ((int32_t)5LL);
if (t2337) {
return ((int32_t)-5LL);
} else {
}
int32_t t2338 = checked_index(((int32_t)0LL), v29059.len, 955);
int32_t t2339 = ((int32_t *)v29059.data)[t2338];
((int32_t *)v29059.data)[t2338] = add_i32(t2339, ((int32_t)1LL), 955);
return ((int32_t)2LL);
}
int32_t bfcore_cycles(Array v29733, Array v29749, Array v29763, Array v29781) {
int32_t t2340 = v29781.len;
int32_t v29813 = t2340;
int32_t v29840 = ((int32_t)0LL);
int32_t v29859 = ((int32_t)0LL);
int32_t v29875 = ((int32_t)0LL);
int32_t t2341 = v29813;
int32_t t2342 = t2341;
for (int32_t v29893 = ((int32_t)0LL); v29893 < t2342; ++v29893) {
int32_t t2343 = v29893;
int32_t t2344 = mul_i32(t2343, ((int32_t)6LL), 966);
int32_t t2345 = checked_index(t2344, v29763.len, 966);
int32_t t2346 = ((int32_t *)v29763.data)[t2345];
bool t2347 = t2346 != ((int32_t)0LL);
if (t2347) {
continue;
} else {
}
int32_t t2348 = checked_index(((int32_t)4LL), v29763.len, 968);
int32_t t2349 = v29893;
((int32_t *)v29763.data)[t2348] = t2349;
v29875 = ((int32_t)1LL);
for (;;) {
int32_t t2350 = v29875;
bool t2351 = t2350 > ((int32_t)0LL);
if (!(t2351)) break;
int32_t t2352 = v29875;
int32_t t2353 = sub_i32(t2352, ((int32_t)1LL), 971);
int32_t t2354 = mul_i32(t2353, ((int32_t)6LL), 971);
int32_t t2355 = add_i32(t2354, ((int32_t)4LL), 971);
int32_t t2356 = checked_index(t2355, v29763.len, 971);
int32_t t2357 = ((int32_t *)v29763.data)[t2356];
int32_t v30038 = t2357;
int32_t t2358 = v30038;
int32_t t2359 = mul_i32(t2358, ((int32_t)6LL), 972);
int32_t v30084 = t2359;
int32_t t2360 = v30084;
int32_t t2361 = checked_index(t2360, v29763.len, 973);
int32_t t2362 = ((int32_t *)v29763.data)[t2361];
bool t2363 = t2362 == ((int32_t)0LL);
if (t2363) {
int32_t t2364 = v29840;
int32_t t2365 = add_i32(t2364, ((int32_t)1LL), 974);
v29840 = t2365;
int32_t t2366 = v30084;
int32_t t2367 = checked_index(t2366, v29763.len, 975);
int32_t t2368 = v29840;
((int32_t *)v29763.data)[t2367] = t2368;
int32_t t2369 = v30084;
int32_t t2370 = add_i32(t2369, ((int32_t)1LL), 976);
int32_t t2371 = checked_index(t2370, v29763.len, 976);
int32_t t2372 = v29840;
((int32_t *)v29763.data)[t2371] = t2372;
int32_t t2373 = v30084;
int32_t t2374 = add_i32(t2373, ((int32_t)2LL), 977);
int32_t t2375 = checked_index(t2374, v29763.len, 977);
int32_t t2376 = v30038;
int32_t t2377 = checked_index(t2376, v29733.len, 977);
int32_t t2378 = ((int32_t *)v29733.data)[t2377];
((int32_t *)v29763.data)[t2375] = t2378;
int32_t t2379 = v30084;
int32_t t2380 = add_i32(t2379, ((int32_t)3LL), 978);
int32_t t2381 = checked_index(t2380, v29763.len, 978);
((int32_t *)v29763.data)[t2381] = ((int32_t)1LL);
int32_t t2382 = v29859;
int32_t t2383 = mul_i32(t2382, ((int32_t)6LL), 979);
int32_t t2384 = add_i32(t2383, ((int32_t)5LL), 979);
int32_t t2385 = checked_index(t2384, v29763.len, 979);
int32_t t2386 = v30038;
((int32_t *)v29763.data)[t2385] = t2386;
int32_t t2387 = v29859;
int32_t t2388 = add_i32(t2387, ((int32_t)1LL), 980);
v29859 = t2388;
} else {
}
int32_t t2389 = v30084;
int32_t t2390 = add_i32(t2389, ((int32_t)2LL), 981);
int32_t t2391 = checked_index(t2390, v29763.len, 981);
int32_t t2392 = ((int32_t *)v29763.data)[t2391];
int32_t v30372 = t2392;
int32_t t2393 = v30372;
int32_t t2394 = v30038;
int32_t t2395 = add_i32(t2394, ((int32_t)1LL), 982);
int32_t t2396 = checked_index(t2395, v29733.len, 982);
int32_t t2397 = ((int32_t *)v29733.data)[t2396];
bool t2398 = t2393 < t2397;
if (t2398) {
int32_t t2399 = v30372;
int32_t t2400 = checked_index(t2399, v29749.len, 983);
int32_t t2401 = ((int32_t *)v29749.data)[t2400];
int32_t v30452 = t2401;
int32_t t2402 = v30452;
int32_t t2403 = mul_i32(t2402, ((int32_t)6LL), 984);
int32_t v30489 = t2403;
int32_t t2404 = v30084;
int32_t t2405 = add_i32(t2404, ((int32_t)2LL), 985);
int32_t t2406 = checked_index(t2405, v29763.len, 985);
int32_t t2407 = ((int32_t *)v29763.data)[t2406];
((int32_t *)v29763.data)[t2406] = add_i32(t2407, ((int32_t)1LL), 985);
int32_t t2408 = v30452;
int32_t t2409 = v30038;
bool t2410 = t2408 == t2409;
if (t2410) {
int32_t t2411 = v30038;
int32_t t2412 = checked_index(t2411, v29781.len, 987);
((int32_t *)v29781.data)[t2412] = ((int32_t)1LL);
} else {
}
{
int32_t t2414 = v30489;
int32_t t2415 = checked_index(t2414, v29763.len, 988);
int32_t t2416 = ((int32_t *)v29763.data)[t2415];
bool t2417 = t2416 == ((int32_t)0LL);
if (t2417) {
int32_t t2418 = v29875;
int32_t t2419 = mul_i32(t2418, ((int32_t)6LL), 989);
int32_t t2420 = add_i32(t2419, ((int32_t)4LL), 989);
int32_t t2421 = checked_index(t2420, v29763.len, 989);
int32_t t2422 = v30452;
((int32_t *)v29763.data)[t2421] = t2422;
int32_t t2423 = v29875;
int32_t t2424 = add_i32(t2423, ((int32_t)1LL), 990);
v29875 = t2424;
goto bf_join_2413; } }
{
int32_t t2425 = v30489;
int32_t t2426 = add_i32(t2425, ((int32_t)3LL), 991);
int32_t t2427 = checked_index(t2426, v29763.len, 991);
int32_t t2428 = ((int32_t *)v29763.data)[t2427];
bool t2429 = t2428 != ((int32_t)0LL);
bool t2430 = t2429;
if (t2430) {
int32_t t2431 = v30489;
int32_t t2432 = checked_index(t2431, v29763.len, 991);
int32_t t2433 = ((int32_t *)v29763.data)[t2432];
int32_t t2434 = v30084;
int32_t t2435 = add_i32(t2434, ((int32_t)1LL), 991);
int32_t t2436 = checked_index(t2435, v29763.len, 991);
int32_t t2437 = ((int32_t *)v29763.data)[t2436];
bool t2438 = t2433 < t2437;
t2430 = t2438; }
if (t2430) {
int32_t t2439 = v30084;
int32_t t2440 = add_i32(t2439, ((int32_t)1LL), 992);
int32_t t2441 = checked_index(t2440, v29763.len, 992);
int32_t t2442 = v30489;
int32_t t2443 = checked_index(t2442, v29763.len, 992);
int32_t t2444 = ((int32_t *)v29763.data)[t2443];
((int32_t *)v29763.data)[t2441] = t2444;
goto bf_join_2413; } }
{
} bf_join_2413: ;
continue;
} else {
}
int32_t t2445 = v29875;
int32_t t2446 = sub_i32(t2445, ((int32_t)1LL), 994);
v29875 = t2446;
int32_t t2447 = v29875;
bool t2448 = t2447 > ((int32_t)0LL);
if (t2448) {
int32_t t2449 = v29875;
int32_t t2450 = sub_i32(t2449, ((int32_t)1LL), 996);
int32_t t2451 = mul_i32(t2450, ((int32_t)6LL), 996);
int32_t t2452 = add_i32(t2451, ((int32_t)4LL), 996);
int32_t t2453 = checked_index(t2452, v29763.len, 996);
int32_t t2454 = ((int32_t *)v29763.data)[t2453];
int32_t t2455 = mul_i32(t2454, ((int32_t)6LL), 996);
int32_t v30895 = t2455;
int32_t t2456 = v30084;
int32_t t2457 = add_i32(t2456, ((int32_t)1LL), 997);
int32_t t2458 = checked_index(t2457, v29763.len, 997);
int32_t t2459 = ((int32_t *)v29763.data)[t2458];
int32_t t2460 = v30895;
int32_t t2461 = add_i32(t2460, ((int32_t)1LL), 997);
int32_t t2462 = checked_index(t2461, v29763.len, 997);
int32_t t2463 = ((int32_t *)v29763.data)[t2462];
bool t2464 = t2459 < t2463;
if (t2464) {
int32_t t2465 = v30895;
int32_t t2466 = add_i32(t2465, ((int32_t)1LL), 998);
int32_t t2467 = checked_index(t2466, v29763.len, 998);
int32_t t2468 = v30084;
int32_t t2469 = add_i32(t2468, ((int32_t)1LL), 998);
int32_t t2470 = checked_index(t2469, v29763.len, 998);
int32_t t2471 = ((int32_t *)v29763.data)[t2470];
((int32_t *)v29763.data)[t2467] = t2471;
} else {
}
} else {
}
int32_t t2472 = v30084;
int32_t t2473 = add_i32(t2472, ((int32_t)1LL), 999);
int32_t t2474 = checked_index(t2473, v29763.len, 999);
int32_t t2475 = ((int32_t *)v29763.data)[t2474];
int32_t t2476 = v30084;
int32_t t2477 = checked_index(t2476, v29763.len, 999);
int32_t t2478 = ((int32_t *)v29763.data)[t2477];
bool t2479 = t2475 == t2478;
if (t2479) {
int32_t t2480 = v29859;
int32_t t2481 = sub_i32(t2480, ((int32_t)1LL), 1000);
int32_t t2482 = mul_i32(t2481, ((int32_t)6LL), 1000);
int32_t t2483 = add_i32(t2482, ((int32_t)5LL), 1000);
int32_t t2484 = checked_index(t2483, v29763.len, 1000);
int32_t t2485 = ((int32_t *)v29763.data)[t2484];
int32_t t2486 = v30038;
bool t2487 = t2485 != t2486;
bool v31095 = t2487;
for (;;) {
int32_t t2488 = v29859;
bool t2489 = t2488 > ((int32_t)0LL);
if (!(t2489)) break;
int32_t t2490 = v29859;
int32_t t2491 = sub_i32(t2490, ((int32_t)1LL), 1002);
v29859 = t2491;
int32_t t2492 = v29859;
int32_t t2493 = mul_i32(t2492, ((int32_t)6LL), 1003);
int32_t t2494 = add_i32(t2493, ((int32_t)5LL), 1003);
int32_t t2495 = checked_index(t2494, v29763.len, 1003);
int32_t t2496 = ((int32_t *)v29763.data)[t2495];
int32_t v31216 = t2496;
int32_t t2497 = v31216;
int32_t t2498 = mul_i32(t2497, ((int32_t)6LL), 1004);
int32_t t2499 = add_i32(t2498, ((int32_t)3LL), 1004);
int32_t t2500 = checked_index(t2499, v29763.len, 1004);
((int32_t *)v29763.data)[t2500] = ((int32_t)0LL);
bool t2501 = v31095;
if (t2501) {
int32_t t2502 = v31216;
int32_t t2503 = checked_index(t2502, v29781.len, 1006);
((int32_t *)v29781.data)[t2503] = ((int32_t)1LL);
} else {
}
int32_t t2504 = v31216;
int32_t t2505 = v30038;
bool t2506 = t2504 == t2505;
if (t2506) {
break;
} else {
}
}
} else {
}
}
}
int32_t t2507 = v29840;
return t2507;
}
int32_t bfcore_ast_links(Array v31605, Array v31619, Array v31637) {
int32_t v31670 = ((int32_t)0LL);
int32_t v31687 = ((int32_t)0LL);
int32_t t2508 = v31605.len;
int32_t t2509 = t2508;
for (int32_t v31703 = ((int32_t)0LL); v31703 < t2509; ++v31703) {
int32_t t2510 = v31703;
int32_t t2511 = ((int32_t *)v31605.data)[t2510];
int32_t v31739 = t2511;
int32_t t2512 = v31739;
bool t2513 = t2512 >= ((int32_t)0LL);
if (t2513) {
int32_t t2514 = v31670;
int32_t t2515 = checked_index(t2514, v31637.len, 1019);
int32_t t2516 = v31739;
((int32_t *)v31637.data)[t2515] = t2516;
int32_t t2517 = v31670;
int32_t t2518 = add_i32(t2517, ((int32_t)1LL), 1020);
v31670 = t2518;
} else {
int32_t t2519 = v31670;
bool t2520 = t2519 < ((int32_t)2LL);
if (t2520) {
return ((int32_t)-1LL);
} else {
}
int32_t t2521 = v31687;
int32_t t2522 = checked_index(t2521, v31619.len, 1024);
int32_t t2523 = v31739;
int32_t t2524 = sub_i32(0, t2523, 1024);
int32_t t2525 = sub_i32(t2524, ((int32_t)1LL), 1024);
((int32_t *)v31619.data)[t2522] = t2525;
int32_t t2526 = v31687;
int32_t t2527 = add_i32(t2526, ((int32_t)1LL), 1025);
int32_t t2528 = checked_index(t2527, v31619.len, 1025);
int32_t t2529 = v31670;
int32_t t2530 = sub_i32(t2529, ((int32_t)2LL), 1025);
int32_t t2531 = checked_index(t2530, v31637.len, 1025);
int32_t t2532 = ((int32_t *)v31637.data)[t2531];
((int32_t *)v31619.data)[t2528] = t2532;
int32_t t2533 = v31687;
int32_t t2534 = add_i32(t2533, ((int32_t)2LL), 1026);
int32_t t2535 = checked_index(t2534, v31619.len, 1026);
int32_t t2536 = v31670;
int32_t t2537 = sub_i32(t2536, ((int32_t)1LL), 1026);
int32_t t2538 = checked_index(t2537, v31637.len, 1026);
int32_t t2539 = ((int32_t *)v31637.data)[t2538];
((int32_t *)v31619.data)[t2535] = t2539;
int32_t t2540 = v31670;
int32_t t2541 = sub_i32(t2540, ((int32_t)1LL), 1027);
v31670 = t2541;
int32_t t2542 = v31687;
int32_t t2543 = add_i32(t2542, ((int32_t)3LL), 1028);
v31687 = t2543;
}
}
int32_t t2544 = v31670;
bool t2545 = t2544 != ((int32_t)1LL);
if (t2545) {
return ((int32_t)-1LL);
} else {
}
int32_t t2546 = v31687;
return t2546;
}
int32_t bfcore_push_slot(Array v32249, int32_t v32268, int32_t v32283) {
int32_t t2547 = v32268;
bool t2548 = t2547 == ((int32_t)0LL);
if (t2548) {
return ((int32_t)0LL);
} else {
}
int32_t t2549 = v32268;
bool t2550 = t2549 < ((int32_t)1LL);
bool t2551 = t2550;
if (!t2551) {
int32_t t2552 = v32268;
int32_t t2553 = v32249.len;
bool t2554 = t2552 > t2553;
t2551 = t2554; }
if (t2551) {
return ((int32_t)-1LL);
} else {
}
int32_t t2555 = v32268;
int32_t t2556 = sub_i32(t2555, ((int32_t)1LL), 1040);
int32_t t2557 = checked_index(t2556, v32249.len, 1040);
int32_t t2558 = ((int32_t *)v32249.data)[t2557];
bool t2559 = t2558 >= ((int32_t)0LL);
if (t2559) {
return ((int32_t)-2LL);
} else {
}
int32_t t2560 = v32268;
int32_t t2561 = sub_i32(t2560, ((int32_t)1LL), 1042);
int32_t t2562 = checked_index(t2561, v32249.len, 1042);
int32_t t2563 = v32283;
((int32_t *)v32249.data)[t2562] = t2563;
return ((int32_t)1LL);
}
int32_t bfcore_scope_step(Array v32646, Array v32665, int32_t v32683, int32_t v32692, int32_t v32705) {
int32_t t2564 = v32683;
bool t2565 = t2564 == ((int32_t)0LL);
if (t2565) {
int32_t t2566 = v32692;
int32_t t2567 = checked_index(t2566, v32646.len, 1049);
int32_t t2568 = ((int32_t *)v32646.data)[t2567];
return t2568;
} else {
}
int32_t t2569 = v32683;
bool t2570 = t2569 == ((int32_t)1LL);
if (t2570) {
int32_t t2571 = v32665.len;
int32_t t2572 = div_i32(t2571, ((int32_t)2LL), 1051);
int32_t t2573 = sub_i32(t2572, ((int32_t)1LL), 1051);
int32_t v32792 = t2573;
int32_t t2574 = v32692;
int32_t t2575 = checked_index(t2574, v32646.len, 1052);
int32_t t2576 = ((int32_t *)v32646.data)[t2575];
int32_t v32835 = t2576;
int32_t t2577 = v32835;
int32_t t2578 = v32705;
bool t2579 = t2577 >= t2578;
if (t2579) {
return ((int32_t)-1LL);
} else {
}
int32_t t2580 = v32792;
int32_t t2581 = mul_i32(t2580, ((int32_t)2LL), 1055);
int32_t t2582 = checked_index(t2581, v32665.len, 1055);
int32_t t2583 = v32692;
((int32_t *)v32665.data)[t2582] = t2583;
int32_t t2584 = v32792;
int32_t t2585 = mul_i32(t2584, ((int32_t)2LL), 1056);
int32_t t2586 = add_i32(t2585, ((int32_t)1LL), 1056);
int32_t t2587 = checked_index(t2586, v32665.len, 1056);
int32_t t2588 = v32835;
((int32_t *)v32665.data)[t2587] = t2588;
int32_t t2589 = v32692;
int32_t t2590 = checked_index(t2589, v32646.len, 1057);
int32_t t2591 = v32792;
((int32_t *)v32646.data)[t2590] = t2591;
int32_t t2592 = v32792;
return t2592;
} else {
}
int32_t t2593 = v32665.len;
int32_t t2594 = div_i32(t2593, ((int32_t)2LL), 1059);
int32_t v33024 = t2594;
for (;;) {
int32_t t2595 = v33024;
int32_t t2596 = v32705;
bool t2597 = t2595 > t2596;
if (!(t2597)) break;
int32_t t2598 = v33024;
int32_t t2599 = sub_i32(t2598, ((int32_t)1LL), 1061);
v33024 = t2599;
int32_t t2600 = v33024;
int32_t t2601 = mul_i32(t2600, ((int32_t)2LL), 1062);
int32_t t2602 = checked_index(t2601, v32665.len, 1062);
int32_t t2603 = ((int32_t *)v32665.data)[t2602];
int32_t t2604 = checked_index(t2603, v32646.len, 1062);
int32_t t2605 = v33024;
int32_t t2606 = mul_i32(t2605, ((int32_t)2LL), 1062);
int32_t t2607 = add_i32(t2606, ((int32_t)1LL), 1062);
int32_t t2608 = checked_index(t2607, v32665.len, 1062);
int32_t t2609 = ((int32_t *)v32665.data)[t2608];
((int32_t *)v32646.data)[t2604] = t2609;
}
int32_t t2610 = v33024;
return t2610;
}
int32_t bfcore_ast_build(Array v33308, Array v33324) {
int32_t t2611 = v33308.len;
int32_t v33356 = t2611;
int32_t t2612 = v33324.len;
int32_t v33385 = t2612;
int32_t t2613 = v33385;
int32_t t2614 = div_i32(t2613, ((int32_t)3LL), 1070);
int32_t t2615 = v33356;
bool t2616 = t2614 < t2615;
if (t2616) {
return ((int32_t)-1LL);
} else {
}
int32_t t2617 = v33385;
int32_t v33453 = t2617;
int32_t v33473 = ((int32_t)0LL);
int32_t t2618 = v33356;
int32_t t2619 = t2618;
bool more33489 = ((int32_t)0LL) <= t2619; for (int32_t v33489=((int32_t)0LL); more33489; more33489=(v33489!=t2619), v33489+=more33489) {
for (;;) {
int32_t t2620 = v33453;
int32_t t2621 = v33385;
bool t2622 = t2620 < t2621;
if (!(t2622)) break;
int32_t t2623 = v33453;
int32_t t2624 = checked_index(t2623, v33324.len, 1076);
int32_t t2625 = ((int32_t *)v33324.data)[t2624];
int32_t v33544 = t2625;
int32_t t2626 = v33489;
int32_t t2627 = v33356;
bool t2628 = t2626 < t2627;
bool t2629 = t2628;
if (t2629) {
int32_t t2630 = v33544;
int32_t t2631 = checked_index(t2630, v33308.len, 1077);
int32_t t2632 = ((int32_t *)v33308.data)[t2631];
int32_t t2633 = v33489;
int32_t t2634 = checked_index(t2633, v33308.len, 1077);
int32_t t2635 = ((int32_t *)v33308.data)[t2634];
bool t2636 = t2632 < t2635;
t2629 = t2636; }
if (t2629) {
break;
} else {
}
int32_t t2637 = v33453;
int32_t t2638 = add_i32(t2637, ((int32_t)1LL), 1079);
v33453 = t2638;
int32_t v33664 = ((int32_t)0LL);
int32_t t2639 = v33453;
int32_t t2640 = v33385;
bool t2641 = t2639 < t2640;
if (t2641) {
int32_t t2642 = v33453;
int32_t t2643 = checked_index(t2642, v33324.len, 1082);
int32_t t2644 = ((int32_t *)v33324.data)[t2643];
int32_t t2645 = add_i32(t2644, ((int32_t)1LL), 1082);
v33664 = t2645;
} else {
}
int32_t t2646 = v33473;
int32_t t2647 = checked_index(t2646, v33324.len, 1083);
int32_t t2648 = v33544;
((int32_t *)v33324.data)[t2647] = t2648;
int32_t t2649 = v33473;
int32_t t2650 = add_i32(t2649, ((int32_t)1LL), 1084);
int32_t t2651 = checked_index(t2650, v33324.len, 1084);
int32_t t2652 = v33664;
((int32_t *)v33324.data)[t2651] = t2652;
int32_t t2653 = v33473;
int32_t t2654 = add_i32(t2653, ((int32_t)2LL), 1085);
int32_t t2655 = checked_index(t2654, v33324.len, 1085);
int32_t t2656 = v33544;
int32_t t2657 = add_i32(t2656, ((int32_t)1LL), 1085);
((int32_t *)v33324.data)[t2655] = t2657;
int32_t t2658 = v33473;
int32_t t2659 = add_i32(t2658, ((int32_t)3LL), 1086);
v33473 = t2659;
}
int32_t t2660 = v33489;
int32_t t2661 = v33356;
bool t2662 = t2660 < t2661;
if (t2662) {
int32_t t2663 = v33453;
int32_t t2664 = sub_i32(t2663, ((int32_t)1LL), 1088);
v33453 = t2664;
int32_t t2665 = v33453;
int32_t t2666 = checked_index(t2665, v33324.len, 1089);
int32_t t2667 = v33489;
((int32_t *)v33324.data)[t2666] = t2667;
} else {
}
}
int32_t t2668 = v33473;
return t2668;
}
int32_t bfcore_module_visit(Array v34095, Array v34115, int32_t v34137, int32_t v34148, int32_t v34159) {
int32_t t2669 = v34159;
bool t2670 = t2669 == ((int32_t)1LL);
if (t2670) {
int32_t t2671 = v34137;
int32_t t2672 = checked_index(t2671, v34095.len, 1096);
((int32_t *)v34095.data)[t2672] = ((int32_t)0LL);
return ((int32_t)0LL);
} else {
}
int32_t t2673 = v34137;
int32_t t2674 = checked_index(t2673, v34095.len, 1098);
int32_t t2675 = ((int32_t *)v34095.data)[t2674];
bool t2676 = t2675 != ((int32_t)0LL);
if (t2676) {
return ((int32_t)-1LL);
} else {
}
int32_t t2677 = v34148;
int32_t t2678 = checked_index(t2677, v34115.len, 1100);
int32_t t2679 = ((int32_t *)v34115.data)[t2678];
bool t2680 = t2679 >= ((int32_t)0LL);
if (t2680) {
int32_t t2681 = v34148;
int32_t t2682 = checked_index(t2681, v34115.len, 1101);
int32_t t2683 = ((int32_t *)v34115.data)[t2682];
int32_t t2684 = v34137;
bool t2685 = t2683 != t2684;
if (t2685) {
return ((int32_t)-2LL);
} else {
}
return ((int32_t)0LL);
} else {
}
int32_t t2686 = v34159;
bool t2687 = t2686 == ((int32_t)2LL);
if (t2687) {
return ((int32_t)-3LL);
} else {
}
int32_t t2688 = v34137;
int32_t t2689 = checked_index(t2688, v34095.len, 1106);
((int32_t *)v34095.data)[t2689] = ((int32_t)1LL);
int32_t t2690 = v34148;
int32_t t2691 = checked_index(t2690, v34115.len, 1107);
int32_t t2692 = v34137;
((int32_t *)v34115.data)[t2691] = t2692;
return ((int32_t)1LL);
}
