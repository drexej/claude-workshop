# Sweep summary

1013 canonical rules (L/R, starting with R), budget up to 10,000,000 steps.

| length | rules | highway | none found | none found & paired | edge |
|---|---|---|---|---|---|
| 2 | 1 | 1 | 0 | 0 | 0 |
| 3 | 3 | 1 | 2 | 0 | 0 |
| 4 | 7 | 3 | 4 | 2 | 0 |
| 5 | 15 | 1 | 14 | 0 | 0 |
| 6 | 31 | 4 | 27 | 6 | 0 |
| 7 | 63 | 10 | 53 | 0 | 0 |
| 8 | 127 | 17 | 110 | 14 | 0 |
| 9 | 255 | 30 | 225 | 0 | 0 |
| 10 | 511 | 67 | 444 | 30 | 0 |

## Period distribution of highways

| period | count | example |
|---|---|---|
| 18 | 32 | RRL |
| 52 | 8 | RRRL |
| 104 | 5 | RL |
| 88 | 5 | RLRLRLRR |
| 168 | 4 | RLRRLLR |
| 42 | 4 | RRLLLRL |
| 108 | 4 | RRRRRLLL |
| 384 | 3 | RRLR |
| 100 | 3 | RRRRRRL |
| 58 | 3 | RRLLLRLR |
| 148 | 3 | RRLLRLRRL |
| 128 | 3 | RLRLLRLLRL |
| 68 | 2 | RRRRL |
| 38 | 2 | RRRLLL |
| 120 | 2 | RRLLLRR |
| 248 | 2 | RRLLLRRR |
| 216 | 2 | RRLRRRLL |
| 46 | 2 | RRLLRLRLL |
| 132 | 2 | RRRRRRRRL |
| 252 | 2 | RRLLLRRRRL |
| 140 | 2 | RRRRRLLLLL |
| 84 | 1 | RRRRRL |
| 296 | 1 | RRLRLLR |
| 268 | 1 | RRRLLLR |
| 92 | 1 | RRRRLLL |

## Latest-onset highways

| rule | onset | period | displacement/period |
|---|---|---|---|
| RRLLRRLRRR | 9,576,269 | 108 | (-2,-2) |
| RRRLLLRRLR | 9,449,049 | 576 | (-4,-4) |
| RRRRRLLLR | 8,744,719 | 664 | (2,2) |
| RRLLLRLRLR | 8,630,353 | 1708 | (8,8) |
| RRRLLLRRR | 6,772,883 | 488 | (2,2) |
| RRLLLRRLRR | 6,387,373 | 224 | (-2,-2) |
| RLRRLRLLRR | 5,290,349 | 200 | (2,-2) |
| RRLRLLR | 5,024,552 | 296 | (-2,-2) |
| RRRLLLRRRR | 4,146,462 | 524 | (-2,-2) |
| RRLLLRRRRL | 3,492,517 | 252 | (-2,2) |
| RRRRLLRRL | 1,858,344 | 520 | (-4,4) |
| RRRRLRRLL | 1,847,577 | 380 | (2,-2) |
| RLRLLLRLLR | 1,568,690 | 528 | (4,4) |
| RRLLLRRR | 1,543,281 | 248 | (-2,2) |
| RRLLRLRRL | 1,210,285 | 148 | (2,2) |
| RRRRLLLRRR | 1,074,003 | 604 | (-2,-2) |
| RRLRLLRRRL | 1,066,100 | 260 | (2,-2) |
| RRRLLLRRLL | 876,010 | 3596 | (12,-12) |
| RLRRLLRRLR | 677,342 | 168 | (2,2) |
| RRLRRRLLLR | 503,302 | 244 | (2,-2) |

## Longest-period highways

| rule | period | onset | displacement/period |
|---|---|---|---|
| RRRLLLRRLL | 3596 | 876,010 | (12,-12) |
| RRLLLRLRLR | 1708 | 8,630,353 | (8,8) |
| RRLRLLRRRR | 1252 | 87,826 | (-4,-4) |
| RRLRLLRLRR | 936 | 232,646 | (2,-2) |
| RRRLLRRLR | 928 | 151,013 | (6,6) |
| RRRRLLLLLR | 816 | 208,519 | (-6,-6) |
| RRRRRLLLR | 664 | 8,744,719 | (2,2) |
| RRRRLLLRRR | 604 | 1,074,003 | (-2,-2) |
| RRRLLLRRLR | 576 | 9,449,049 | (-4,-4) |
| RRRRLLLR | 532 | 55,909 | (2,-2) |
| RLRLLLRLLR | 528 | 1,568,690 | (4,4) |
| RRRLLLRRRR | 524 | 4,146,462 | (-2,-2) |
| RRRRLLRRL | 520 | 1,858,344 | (-4,4) |
| RRRLLLRRR | 488 | 6,772,883 | (2,2) |
| RLRRRLRLL | 476 | 11,775 | (4,4) |
| RRLRLLRR | 436 | 109,818 | (2,-2) |
| RRLR | 384 | 256,241 | (-4,-4) |
| RRLRRRLR | 384 | 256,241 | (-4,-4) |
| RRRRLRLLRR | 384 | 13,005 | (2,2) |
| RRRRLRRLL | 380 | 1,847,577 | (2,-2) |

## No highway found, not paired (827)

Bounding box at end of budget (a square-ish box ~ sqrt(steps) suggests chaotic growth).

| rule | width | height |
|---|---|---|
| RLL | 392 | 379 |
| RLR | 495 | 465 |
| RLLL | 342 | 332 |
| RLRR | 396 | 400 |
| RLLLL | 308 | 326 |
| RLLLR | 40 | 38 |
| RLLRL | 499 | 410 |
| RLLRR | 44 | 46 |
| RLRLL | 457 | 473 |
| RLRLR | 378 | 367 |
| RLRRL | 494 | 474 |
| RLRRR | 355 | 329 |
| RRLLL | 43 | 43 |
| RRLLR | 37 | 38 |
| RRLRL | 390 | 339 |
| RRLRR | 1295 | 1293 |
| RRRLL | 35 | 34 |
| RRRLR | 403 | 304 |
| RLLLLL | 289 | 308 |
| RLLLRL | 362 | 368 |
| RLLLRR | 362 | 360 |
| RLLRLL | 392 | 379 |
| RLLRLR | 418 | 367 |
| RLLRRL | 496 | 497 |
| RLRLLL | 333 | 324 |
| RLRLLR | 365 | 330 |
| RLRLRR | 376 | 432 |
| RLRRLL | 432 | 408 |
| RLRRLR | 495 | 465 |
| RLRRRL | 1584 | 1584 |
| RLRRRR | 329 | 319 |
| RRLLLR | 379 | 348 |
| RRLLRL | 301 | 316 |
| RRLRLL | 332 | 412 |
| RRLRLR | 321 | 334 |
| RRLRRR | 321 | 322 |
| RRRLRL | 346 | 300 |
| RRRLRR | 345 | 359 |
| RRRRLR | 356 | 341 |
| RLLLLLL | 298 | 293 |
| RLLLLLR | 26 | 26 |
| RLLLLRL | 166 | 164 |
| RLLLLRR | 506 | 502 |
| RLLLRLL | 345 | 356 |
| RLLLRLR | 361 | 355 |
| RLLLRRL | 592 | 592 |
| RLLLRRR | 260 | 252 |
| RLLRLLL | 369 | 353 |
| RLLRLLR | 253 | 232 |
| RLLRLRL | 366 | 391 |
| RLLRLRR | 428 | 331 |
| RLLRRLL | 246 | 256 |
| RLLRRLR | 244 | 238 |
| RLLRRRL | 342 | 328 |
| RLLRRRR | 30 | 32 |
| RLRLLLL | 147 | 151 |
| RLRLLLR | 312 | 300 |
| RLRLLRL | 501 | 500 |
| RLRLLRR | 333 | 320 |
| RLRLRLL | 626 | 540 |
| RLRLRLR | 459 | 640 |
| RLRLRRL | 357 | 386 |
| RLRLRRR | 313 | 305 |
| RLRRLLL | 386 | 369 |
| RLRRLRL | 435 | 597 |
| RLRRLRR | 479 | 433 |
| RLRRRLL | 1584 | 1583 |
| RLRRRLR | 411 | 386 |
| RLRRRRL | 1583 | 1585 |
| RLRRRRR | 274 | 296 |
| RRLLLLL | 26 | 26 |
| RRLLLLR | 230 | 229 |
| RRLLRLL | 154 | 151 |
| RRLLRRL | 259 | 253 |
| RRLLRRR | 24 | 25 |
| RRLRLLL | 362 | 358 |
| RRLRLRL | 322 | 391 |
| RRLRLRR | 1930 | 1928 |
| RRLRRRL | 496 | 391 |
| RRLRRRR | 1294 | 1294 |

…and 747 more.
