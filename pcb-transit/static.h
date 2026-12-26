// Auto-generated from Tranzy OpenData API (SCTP Iasi)
// Generated at: 2026-12-22T12:17:14.955Z
// Unique tram stations: 61

#pragma once
#include <stdint.h>
#include <stddef.h>

struct TramRoute {
  int routeId;
  uint32_t color;
};

struct Station {
  uint16_t ledIndex;
  float lat;
  float lon;
};

const uint16_t UNIQUE_TRAM_STATIONS = 61;

// Modify only tram colours as wanted
const TramRoute TRAM_ROUTES[] = {
  { 41  , 0xFF0080 }, // 1  - roz
  { 81  , 0x00FF00 }, // 3  - verde
  { 85  , 0xFF4000 }, // 5  - portocaliu
  { 19  , 0x8000FF }, // 6  - mov
  { 105 , 0x0000FF }, // 7  - albastru
  { 13  , 0xFFA000 }, // 8  - galben
  { 23  , 0x80FF40 }, // 9  - verde lime
  { 18  , 0xFF0000 }, // 11 - rosu
  { 1   , 0x00FFFF }, // 13 - turcoaz
};

const size_t NUM_TRAM_ROUTES = sizeof(TRAM_ROUTES) / sizeof(TRAM_ROUTES[0]);

const Station STATIONS[] = {
  {  0, 47.168645f, 27.540995f }, // Dacia
  {  1, 47.166699f, 27.544714f }, // Columnei
  {  2, 47.166727f, 27.550759f }, // Bicaz
  {  3, 47.166486f, 27.557345f }, // Zimbru
  {  4, 47.163219f, 27.564559f }, // Minerva (doar inbound - 1)
  {  5, 47.162180f, 27.566780f }, // Familial (doar outbound - 0)
  {  6, 47.160457f, 27.573101f }, // Pasaj Alexandru cel Bun
  {  7, 47.166440f, 27.570350f }, // Gară
  {  8, 47.171256f, 27.560850f }, // Octav Bancilă
  {  9, 47.173434f, 27.551266f }, // Moara 1 Mai
  { 10, 47.173240f, 27.544944f }, // Sergent Grigore Ioan
  { 11, 47.172345f, 27.537600f }, // Canta
  { 12, 47.168180f, 27.568443f }, // Str. Bacinschi
  { 13, 47.167865f, 27.573016f }, // Voința (doar inbound - 1)
  { 14, 47.165534f, 27.580773f }, // Piața Unirii
  { 15, 47.164123f, 27.585556f }, // Filarmonică
  { 16, 47.164123f, 27.590576f }, // Tg. Cucu
  { 17, 47.168657f, 27.576862f }, // Piața Mihai Eminescu
  { 18, 47.175178f, 27.571920f }, // Universitate
  { 19, 47.180698f, 27.567326f }, // Triumf
  { 20, 47.184040f, 27.564425f }, // George Coșbuc
  { 21, 47.186060f, 27.562744f }, // Stadion
  { 22, 47.190670f, 27.558780f }, // Copou
  { 23, 47.163185f, 27.597324f }, // Pădurii
  { 24, 47.162449f, 27.605574f }, // Ateneu
  { 25, 47.161480f, 27.608510f }, // Tătărași Nord
  { 26, 47.159947f, 27.614035f }, // Dr. Savini
  { 27, 47.158949f, 27.619732f }, // Flora
  { 28, 47.156238f, 27.623954f }, // Tătărași Sud
  { 29, 47.154023f, 27.631950f }, // I.P.A.
  { 30, 47.151968f, 27.636270f }, // Phoenix
  { 31, 47.152494f, 27.642355f }, // Hotel Amadeo
  { 32, 47.152972f, 27.648507f }, // Rond vechi Dancu
  { 33, 47.152358f, 27.655514f }, // Blocuri Dancu
  { 34, 47.151770f, 27.659570f }, // Dancu
  { 35, 47.152930f, 27.622081f }, // Blocuri Metalurgie (doar outbound - 0)
  { 36, 47.151082f, 27.621206f }, // Pod Metalurgie
  { 37, 47.147940f, 27.620232f }, // C.F.S. II
  { 38, 47.145763f, 27.619947f }, // Piața Ing. Virgil Săhleanu (spre Baza 3 dinspre Tătărași)
  { 39, 47.144175f, 27.629664f }, // Fabrica de Ulei
  { 40, 47.143379f, 27.635757f }, // Tehnoton
  { 41, 47.143445f, 27.642945f }, // Rond Țuțora
  { 42, 47.145728f, 27.618611f }, // Piața Ing. Virgil Săhleanu (dinspre Baza 3)
  { 43, 47.146976f, 27.609857f }, // Baza 3
  { 44, 47.149639f, 27.602741f }, // Silk District (spre Tudor)
  { 45, 47.156595f, 27.603370f }, // Tudor Vladimirescu
  { 46, 47.158977f, 27.600090f }, // Bucșinescu
  { 47, 47.159266f, 27.587660f }, // Palatul Culturii
  { 48, 47.149940f, 27.586177f }, // Podu Roș (3)
  { 49, 47.150947f, 27.589362f }, // Podu Roș (1)
  { 50, 47.149099f, 27.595219f }, // Țesătura
  { 51, 47.148266f, 27.600716f }, // Silk District (spre Țesătura)
  { 52, 47.146345f, 27.590127f }, // Piața Nicolina
  { 53, 47.147514f, 27.581455f }, // Vamă (doar outbound - 0)
  { 54, 47.149759f, 27.578161f }, // Gara Nicolina
  { 55, 47.156693f, 27.574382f }, // Podul de Piatră
  { 56, 47.142896f, 27.580478f }, // Pod Nicolina
  { 57, 47.138722f, 27.577888f }, // Tudor Neculai
  { 58, 47.133630f, 27.572234f }, // C.U.G. I
  { 59, 47.128957f, 27.568985f }, // Spital Providenta
  { 60, 47.123680f, 27.567643f }, // Spital Elytis
};
const size_t NUM_STATIONS = sizeof(STATIONS) / sizeof(STATIONS[0]);
