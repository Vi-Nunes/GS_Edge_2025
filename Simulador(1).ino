#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <avr/pgmspace.h>

// --------- CONFIG LCD 20x4 I2C ---------
LiquidCrystal_I2C lcd(0x27, 20, 4);

// --------- PINOS ---------
#define VRX A0
#define VRY A1
#define SW 2
#define BUZZ 8
#define BTN_BACK 7

// --------- GLOBAIS ---------
int menuIndex = 0;
const int totalMenus = 3; // Resposta Livre, Testes, Configuração
bool inSubmenu = false;
unsigned long perguntaTempo = 30000UL; // 60s padrão
int idioma = 0; // 0 = PT, 1 = EN

// joystick thresholds
const int upT = 300, downT = 700, leftT = 300, rightT = 700;
unsigned long lastNav = 0, navDeb = 180;

// buffer para ler PROGMEM
char buf[80];

// lê string do PROGMEM
void readProgmemString(const char *const ptr, char *outBuf, uint8_t bufSize) {
  strncpy_P(outBuf, ptr, bufSize - 1);
  outBuf[bufSize - 1] = '\0';
}

// --------- INTRO ---------
void intro() {
  lcd.clear();
  lcd.setCursor(0,1);
  lcd.print("      Base 64       ");
  delay(1200);
}

// -------------------- STRINGS PT (0) --------------------
const char s_menu_pt[] PROGMEM = "Simulador Entrevista";
const char s_resposta_pt[] PROGMEM = "Resposta Livre";
const char s_testes_pt[] PROGMEM = "Testes";
const char s_config_pt[] PROGMEM = "Configuracao";

const char s_instr_resposta_pt[] PROGMEM = "--Resposta Livre--";
const char s_instr_resp_lin1_pt[] PROGMEM = "Resp. no tempo";
const char s_instr_resp_lin2_pt[] PROGMEM = "joystick p/ iniciar";
const char s_instr_resp_lin3_pt[] PROGMEM = "Botao p/ menu";

const char s_instr_testes_pt[] PROGMEM = "--Testes--";
const char s_instr_tests_lin1_pt[] PROGMEM = "joystick p/ select";
const char s_instr_tests_lin2_pt[] PROGMEM = "joystick p/ iniciar";
const char s_instr_tests_lin3_pt[] PROGMEM = "Botao p/ menu";

const char s_resultado_pt[] PROGMEM = "RESULTADO";
const char s_acertos_pt[] PROGMEM = "Acertos: ";
const char s_erros_pt[] PROGMEM = "Erros:   ";
const char s_voltar_pt[] PROGMEM = "Voltar (BTN)";

const char s_config_title_pt[] PROGMEM = "--Configuracao--";
const char s_tempo_ajustado_pt[] PROGMEM = "Tempo ajustado!";

const char s_select_language_pt[] PROGMEM = "Select Language:";
const char s_portuguese_pt[] PROGMEM = "Portugues";
const char s_english_pt[] PROGMEM = "English";

// --------- PERGUNTAS DISSERTATIVAS PT ----------
const char qd0_pt[] PROGMEM = "Fale sobre voce.";
const char qd1_pt[] PROGMEM = "Maior desafio?";
const char qd2_pt[] PROGMEM = "Pq quer este cargo?";
const char qd3_pt[] PROGMEM = "Pressao: como agir?";
const char qd4_pt[] PROGMEM = "Principal qualidade?";
const char *const perguntasDissertativas_pt[] PROGMEM = {qd0_pt, qd1_pt, qd2_pt, qd3_pt, qd4_pt};
const uint8_t QNTD_DISsert = 5;

// --------- TESTES (MÚLTIPLA ESCOLHA) PT ----------
const char pa0_pt[] PROGMEM = "Melhor atitude?";
const char pa1_pt[] PROGMEM = "O que e liderar?";
const char pa2_pt[] PROGMEM = "Reacao a erros?";
const char pa3_pt[] PROGMEM = "Qual a prioridade?";
const char pa4_pt[] PROGMEM = "Conversa eficaz:";
const char *const perguntasAlt_pt[] PROGMEM = {pa0_pt, pa1_pt, pa2_pt, pa3_pt, pa4_pt};

const char pa0a_pt[] PROGMEM = "Reclamar";
const char pa0b_pt[] PROGMEM = "Atrasar";
const char pa0c_pt[] PROGMEM = "Ignorar";
const char pa0d_pt[] PROGMEM = "Colaborar";

const char pa1a_pt[] PROGMEM = "Ordenar";
const char pa1b_pt[] PROGMEM = "Inspirar";
const char pa1c_pt[] PROGMEM = "Punir";
const char pa1d_pt[] PROGMEM = "Ignorar";

const char pa2a_pt[] PROGMEM = "Culpar";
const char pa2b_pt[] PROGMEM = "Esconder";
const char pa2c_pt[] PROGMEM = "Aprender";
const char pa2d_pt[] PROGMEM = "Ignorar";

const char pa3a_pt[] PROGMEM = "Foco";
const char pa3b_pt[] PROGMEM = "Velocidade";
const char pa3c_pt[] PROGMEM = "Forca";
const char pa3d_pt[] PROGMEM = "Aventura";

const char pa4a_pt[] PROGMEM = "Falar muito";
const char pa4b_pt[] PROGMEM = "Interromper";
const char pa4c_pt[] PROGMEM = "Ouvir bem";
const char pa4d_pt[] PROGMEM = "Adivinhar";

const char *const alt00_pt[] PROGMEM = {pa0a_pt, pa0b_pt, pa0c_pt, pa0d_pt};
const char *const alt01_pt[] PROGMEM = {pa1a_pt, pa1b_pt, pa1c_pt, pa1d_pt};
const char *const alt02_pt[] PROGMEM = {pa2a_pt, pa2b_pt, pa2c_pt, pa2d_pt};
const char *const alt03_pt[] PROGMEM = {pa3a_pt, pa3b_pt, pa3c_pt, pa3d_pt};
const char *const alt04_pt[] PROGMEM = {pa4a_pt, pa4b_pt, pa4c_pt, pa4d_pt};
const char *const *const alternativasAll_pt[] PROGMEM = {alt00_pt, alt01_pt, alt02_pt, alt03_pt, alt04_pt};

// -------------------- STRINGS EN (1) --------------------
const char s_menu_en[] PROGMEM = "Interview Simulator";
const char s_resposta_en[] PROGMEM = "Free Answer";
const char s_testes_en[] PROGMEM = "Tests";
const char s_config_en[] PROGMEM = "Settings";

const char s_instr_resposta_en[] PROGMEM = "--Free Answer--";
const char s_instr_resp_lin1_en[] PROGMEM = "Answer in time";
const char s_instr_resp_lin2_en[] PROGMEM = "joystick to start";
const char s_instr_resp_lin3_en[] PROGMEM = "Button to menu";

const char s_instr_testes_en[] PROGMEM = "--Tests--";
const char s_instr_tests_lin1_en[] PROGMEM = "joystick to select";
const char s_instr_tests_lin2_en[] PROGMEM = "joystick to start";
const char s_instr_tests_lin3_en[] PROGMEM = "Button to menu";

const char s_resultado_en[] PROGMEM = "RESULT";
const char s_acertos_en[] PROGMEM = "Correct: ";
const char s_erros_en[] PROGMEM = "Wrong:   ";
const char s_voltar_en[] PROGMEM = "Back (BTN)";

const char s_config_title_en[] PROGMEM = "--Settings--";
const char s_tempo_ajustado_en[] PROGMEM = "Time set!";

const char s_select_language_en[] PROGMEM = "Select Language:";
const char s_portuguese_en[] PROGMEM = "Portuguese";
const char s_english_en[] PROGMEM = "English";

// --------- PERGUNTAS DISSERTATIVAS EN (reduzidas) ----------
const char qd0_en[] PROGMEM = "Tell about you.";
const char qd1_en[] PROGMEM = "Biggest challenge?";
const char qd2_en[] PROGMEM = "Why this job?";
const char qd3_en[] PROGMEM = "Pressure: reaction?";
const char qd4_en[] PROGMEM = "Main strength?";
const char *const perguntasDissertativas_en[] PROGMEM = {qd0_en, qd1_en, qd2_en, qd3_en, qd4_en};

// --------- TESTES (MÚLTIPLA ESCOLHA) EN ----------
const char pa0_en[] PROGMEM = "Best attitude?";
const char pa1_en[] PROGMEM = "What is lead?";
const char pa2_en[] PROGMEM = "Errors reaction?";
const char pa3_en[] PROGMEM = "Top priority?";
const char pa4_en[] PROGMEM = "Effective talk:";
const char *const perguntasAlt_en[] PROGMEM = {pa0_en, pa1_en, pa2_en, pa3_en, pa4_en};

const char pa0a_en[] PROGMEM = "Complain";
const char pa0b_en[] PROGMEM = "Delay";
const char pa0c_en[] PROGMEM = "Ignore";
const char pa0d_en[] PROGMEM = "Cooperate";

const char pa1a_en[] PROGMEM = "Order";
const char pa1b_en[] PROGMEM = "Inspire";
const char pa1c_en[] PROGMEM = "Punish";
const char pa1d_en[] PROGMEM = "Ignore";

const char pa2a_en[] PROGMEM = "Blame";
const char pa2b_en[] PROGMEM = "Hide";
const char pa2c_en[] PROGMEM = "Learn";
const char pa2d_en[] PROGMEM = "Ignore";

const char pa3a_en[] PROGMEM = "Focus";
const char pa3b_en[] PROGMEM = "Speed";
const char pa3c_en[] PROGMEM = "Strength";
const char pa3d_en[] PROGMEM = "Adventure";

const char pa4a_en[] PROGMEM = "Talk a lot";
const char pa4b_en[] PROGMEM = "Interrupt";
const char pa4c_en[] PROGMEM = "Listen well";
const char pa4d_en[] PROGMEM = "Guess";

const char *const alt00_en[] PROGMEM = {pa0a_en, pa0b_en, pa0c_en, pa0d_en};
const char *const alt01_en[] PROGMEM = {pa1a_en, pa1b_en, pa1c_en, pa1d_en};
const char *const alt02_en[] PROGMEM = {pa2a_en, pa2b_en, pa2c_en, pa2d_en};
const char *const alt03_en[] PROGMEM = {pa3a_en, pa3b_en, pa3c_en, pa3d_en};
const char *const alt04_en[] PROGMEM = {pa4a_en, pa4b_en, pa4c_en, pa4d_en};
const char *const *const alternativasAll_en[] PROGMEM = {alt00_en, alt01_en, alt02_en, alt03_en, alt04_en};

// -------------------- HELPERS PARA SELEÇÃO DE STRING POR IDIOMA --------------------
const char* getMenuTitlePtr() {
  return (idioma==0) ? s_menu_pt : s_menu_en;
}
const char* getMenuItemPtr(int idx) {
  if(idioma==0){
    if(idx==0) return s_resposta_pt;
    if(idx==1) return s_testes_pt;
    return s_config_pt;
  } else {
    if(idx==0) return s_resposta_en;
    if(idx==1) return s_testes_en;
    return s_config_en;
  }
}
const char* getInstrRespTitlePtr(){ return (idioma==0)?s_instr_resposta_pt:s_instr_resposta_en; }
const char* getInstrRespL1Ptr(){ return (idioma==0)?s_instr_resp_lin1_pt:s_instr_resp_lin1_en; }
const char* getInstrRespL2Ptr(){ return (idioma==0)?s_instr_resp_lin2_pt:s_instr_resp_lin2_en; }
const char* getInstrRespL3Ptr(){ return (idioma==0)?s_instr_resp_lin3_pt:s_instr_resp_lin3_en; }

const char* getInstrTestsTitlePtr(){ return (idioma==0)?s_instr_testes_pt:s_instr_testes_en; }
const char* getInstrTestsL1Ptr(){ return (idioma==0)?s_instr_tests_lin1_pt:s_instr_tests_lin1_en; }
const char* getInstrTestsL2Ptr(){ return (idioma==0)?s_instr_tests_lin2_pt:s_instr_tests_lin2_en; }
const char* getInstrTestsL3Ptr(){ return (idioma==0)?s_instr_tests_lin3_pt:s_instr_tests_lin3_en; }

const char* getResultadoPtr(){ return (idioma==0)?s_resultado_pt:s_resultado_en; }
const char* getAcertosPtr(){ return (idioma==0)?s_acertos_pt:s_acertos_en; }
const char* getErrosPtr(){ return (idioma==0)?s_erros_pt:s_erros_en; }
const char* getVoltarPtr(){ return (idioma==0)?s_voltar_pt:s_voltar_en; }

const char* getConfigTitlePtr(){ return (idioma==0)?s_config_title_pt:s_config_title_en; }
const char* getTempoAjustadoPtr(){ return (idioma==0)?s_tempo_ajustado_pt:s_tempo_ajustado_en; }

// seleciona arrays de perguntas/alternativas conforme idioma
const char *const *getPerguntasDissertativasArray(){
  return (idioma==0) ? (const char *const *)perguntasDissertativas_pt : (const char *const *)perguntasDissertativas_en;
}
const char *const *getPerguntasAltArray(){
  return (idioma==0) ? (const char *const *)perguntasAlt_pt : (const char *const *)perguntasAlt_en;
}
const char *const *const *getAlternativasAllArray(){
  return (idioma==0) ? (const char *const *const *)alternativasAll_pt : (const char *const *const *)alternativasAll_en;
}

// -------------------- SELEÇÃO DE IDIOMA (TELA INICIAL) --------------------
void selecionarIdioma(){
  int sel = 0; // 0 = PT, 1 = EN
  int ultimoSel = -1;
  unsigned long last = 0;

  while(true){
    if(sel != ultimoSel){
      lcd.clear();
      readProgmemString((idioma==0)?s_select_language_pt:s_select_language_en, buf, sizeof(buf));
      lcd.setCursor(0,0); lcd.print(buf);

      // opções
      readProgmemString(s_portuguese_pt, buf, sizeof(buf)); // "Português" (pt string short)
      lcd.setCursor(0,1); if(sel==0) lcd.print("> "); else lcd.print("  "); lcd.print(buf);

      readProgmemString(s_english_en, buf, sizeof(buf)); // "English"
      lcd.setCursor(0,2); if(sel==1) lcd.print("> "); else lcd.print("  "); lcd.print(buf);

      lcd.setCursor(0,3);
      readProgmemString(s_instr_resp_lin3_pt, buf, sizeof(buf)); // reuse "Botao p/ menu" as hint for back btn in PT; we will not fully translate here
      // show nothing or small hint
      ultimoSel = sel;
    }

    int y = analogRead(VRY);
    bool sw = digitalRead(SW)==LOW;
    if(millis() - last > 150){
      if(y < upT){ sel = 0; last = millis(); }
      else if(y > downT){ sel = 1; last = millis(); }
    }

    if(sw){
      delay(60);
      if(digitalRead(SW)==LOW){
        idioma = sel;
        // small confirmation
        lcd.clear();
        readProgmemString((idioma==0)?s_select_language_pt:s_select_language_en, buf, sizeof(buf));
        lcd.setCursor(0,0); lcd.print(buf);
        if(idioma==0) readProgmemString(s_portuguese_pt, buf, sizeof(buf));
        else readProgmemString(s_english_en, buf, sizeof(buf));
        lcd.setCursor(0,1); lcd.print(buf);
        delay(600);
        return;
      }
    }
    // no back action on language selection; loop continues
    delay(80);
  }
}

// --------- MENU ---------
void mostrarMenu() {
  lcd.clear();
  // title
  const char* titlePtr = getMenuTitlePtr();
  readProgmemString(titlePtr, buf, sizeof(buf));
  lcd.setCursor(0,0);
  lcd.print(buf);

  for (int i=0; i<totalMenus; i++) {
    lcd.setCursor(0,i+1);
    if(i==menuIndex) lcd.print("> ");
    else lcd.print("  ");
    const char* itemPtr = getMenuItemPtr(i);
    readProgmemString(itemPtr, buf, sizeof(buf));
    lcd.print(buf);
  }
}

// --------- SETUP ---------
void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(SW, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);
  pinMode(BUZZ, OUTPUT);
  intro();
  selecionarIdioma(); // -> escolhe idioma antes do menu
  mostrarMenu();
}

// --------- LOOP ---------
void loop() {
  int y = analogRead(VRY);
  bool sw = digitalRead(SW)==LOW;

  if(!inSubmenu){
    if(millis()-lastNav > navDeb){
      if(y<upT){ menuIndex--; if(menuIndex<0) menuIndex=totalMenus-1; mostrarMenu(); lastNav=millis();}
      else if(y>downT){ menuIndex++; if(menuIndex>=totalMenus) menuIndex=0; mostrarMenu(); lastNav=millis();}
      else if(sw){
        inSubmenu=true;
        if(menuIndex==0) instrucoesRespostaLivre();
        else if(menuIndex==1) instrucoesTestes();
        else if(menuIndex==2) configurarTempo();
        inSubmenu=false;
        mostrarMenu();
      }
    }
  }
}

// --------- INSTRUÇÕES ---------
void instrucoesRespostaLivre(){
  lcd.clear();
  readProgmemString(getInstrRespTitlePtr(), buf, sizeof(buf));
  lcd.setCursor(1,0); lcd.print(buf);

  readProgmemString(getInstrRespL1Ptr(), buf, sizeof(buf));
  lcd.setCursor(0,1); lcd.print(buf);

  readProgmemString(getInstrRespL2Ptr(), buf, sizeof(buf));
  lcd.setCursor(0,2); lcd.print(buf);

  // third line (back/menu)
  if(idioma==0) readProgmemString(s_instr_resp_lin3_pt, buf, sizeof(buf));
  else readProgmemString(s_instr_resp_lin3_en, buf, sizeof(buf));
  lcd.setCursor(0,3); lcd.print(buf);

  while(true){
    if(digitalRead(SW)==LOW){ delay(50); if(digitalRead(SW)==LOW){ iniciarRespostaLivre(); break;}}
    if(digitalRead(BTN_BACK)==LOW) break;
  }
}

void instrucoesTestes(){
  lcd.clear();
  readProgmemString(getInstrTestsTitlePtr(), buf, sizeof(buf));
  lcd.setCursor(5,0); lcd.print(buf);

  readProgmemString(getInstrTestsL1Ptr(), buf, sizeof(buf));
  lcd.setCursor(0,1); lcd.print(buf);

  readProgmemString(getInstrTestsL2Ptr(), buf, sizeof(buf));
  lcd.setCursor(0,2); lcd.print(buf);

  if(idioma==0) readProgmemString(s_instr_resp_lin3_pt, buf, sizeof(buf));
  else readProgmemString(s_instr_resp_lin3_en, buf, sizeof(buf));
  lcd.setCursor(0,3); lcd.print(buf);

  while(true){
    if(digitalRead(SW)==LOW){ delay(50); if(digitalRead(SW)==LOW){ iniciarTestes(); break;}}
    if(digitalRead(BTN_BACK)==LOW) break;
  }
}

// --------- RESPOSTA LIVRE ---------
void iniciarRespostaLivre(){
  const char *const *perguntasArr = getPerguntasDissertativasArray();

  for(uint8_t i=0;i<QNTD_DISsert;i++){
    const char *ptr;
    memcpy_P(&ptr,&perguntasArr[i],sizeof(ptr));
    readProgmemString(ptr,buf,sizeof(buf));

    unsigned long start = millis();
    int ultimoRestante = -1;

    while (millis() - start < perguntaTempo) {

      unsigned long restante = (perguntaTempo - (millis() - start)) / 1000;

      // redesenha apenas se mudou o tempo
      if (restante != ultimoRestante) {
        lcd.clear();
        // label "Pergunta X:" or "Question X:"
        if(idioma==0){
          lcd.setCursor(0,0); lcd.print("Pergunta "); lcd.print(i+1); lcd.print(":");
        } else {
          lcd.setCursor(0,0); lcd.print("Question "); lcd.print(i+1); lcd.print(":");
        }
        lcd.setCursor(0,1); lcd.print(buf);
        if(idioma==0){
          lcd.setCursor(0,2); lcd.print("Tempo: "); lcd.print(restante); lcd.print("s");
          lcd.setCursor(0,3); lcd.print("Joystick p/ avancar");
        } else {
          lcd.setCursor(0,2); lcd.print("Time: "); lcd.print(restante); lcd.print("s");
          lcd.setCursor(0,3); lcd.print("Joystick to next");
        }
        ultimoRestante = restante;
      }

      // aviso sonoro
      if (restante <= 10) tone(BUZZ, 1000);
      else noTone(BUZZ);

      // ➤ VOLTAR AO MENU
      if (digitalRead(BTN_BACK) == LOW) { 
        noTone(BUZZ);
        return; 
      }

      // ➤ NOVO: CLICOU NO JOYSTICK → IR PARA PRÓXIMA PERGUNTA
      if (digitalRead(SW) == LOW) {
        delay(50);
        if (digitalRead(SW) == LOW) {
          while (digitalRead(SW) == LOW) delay(10); // aguarda soltar
          noTone(BUZZ);
          break;  // ← PASSA para a próxima pergunta
        }
      }

      delay(100);
    }

    noTone(BUZZ);
  }
}

// --------- TESTES ---------
void iniciarTestes() {

  // gabarito: D, B, C, A, C  → posições: 3,1,2,0,2
  const uint8_t gabarito[5] = {3,1,2,0,2};

  int acertos = 0;

  const char *const *perguntasArr = getPerguntasAltArray();
  const char *const *const *alternativasAll = getAlternativasAllArray();

  for (uint8_t i = 0; i < 5; i++) {

    // -------- LER PERGUNTA --------
    const char *ptrPerg;
    memcpy_P(&ptrPerg, &perguntasArr[i], sizeof(ptrPerg));
    readProgmemString(ptrPerg, buf, sizeof(buf));

    // -------- LER ALTERNATIVAS --------
    const char *const *ptrLista;
    memcpy_P(&ptrLista, &alternativasAll[i], sizeof(ptrLista));

    char alt0[20], alt1[20], alt2[20], alt3[20];
    readProgmemString((const char*)pgm_read_word(&ptrLista[0]), alt0, sizeof(alt0));
    readProgmemString((const char*)pgm_read_word(&ptrLista[1]), alt1, sizeof(alt1));
    readProgmemString((const char*)pgm_read_word(&ptrLista[2]), alt2, sizeof(alt2));
    readProgmemString((const char*)pgm_read_word(&ptrLista[3]), alt3, sizeof(alt3));

    // seleção
    int sel = 0;
    int pagina = 0;    // 0 = A/B | 1 = C/D
    int ultimoSel = -1;
    int ultimaPag = -1;

    while (true) {

      if (sel != ultimoSel || pagina != ultimaPag) {
        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print(i + 1);
        lcd.print(")");
        lcd.print(buf);

        if (pagina == 0) {
          lcd.setCursor(0, 2);
          lcd.print(sel == 0 ? ">A) " : " A) ");
          lcd.print(alt0);

          lcd.setCursor(0, 3);
          lcd.print(sel == 1 ? ">B) " : " B) ");
          lcd.print(alt1);
        } else {
          lcd.setCursor(0, 2);
          lcd.print(sel == 2 ? ">C) " : " C) ");
          lcd.print(alt2);

          lcd.setCursor(0, 3);
          lcd.print(sel == 3 ? ">D) " : " D) ");
          lcd.print(alt3);
        }

        ultimoSel = sel;
        ultimaPag = pagina;
      }

      int y = analogRead(VRY);

      if (y < upT) {
        sel--;
        if (sel < 0) sel = 3;
        pagina = (sel < 2) ? 0 : 1;
        delay(200);
      }
      else if (y > downT) {
        sel++;
        if (sel > 3) sel = 0;
        pagina = (sel < 2) ? 0 : 1;
        delay(200);
      }

      if (digitalRead(SW) == LOW) {
        delay(50);
        if (digitalRead(SW) == LOW) {

          // verifica acerto
          if(sel == gabarito[i])
            acertos++;

          while (digitalRead(SW) == LOW) delay(10);
          break;
        }
      }

      if (digitalRead(BTN_BACK) == LOW) return;
    }
  }

  // ----------- TELA FINAL DE RESULTADO --------------
  lcd.clear();
  readProgmemString(getResultadoPtr(), buf, sizeof(buf));
  lcd.setCursor(4,0); lcd.print(buf);

  readProgmemString(getAcertosPtr(), buf, sizeof(buf));
  lcd.setCursor(0,1); lcd.print(buf); lcd.print(acertos);

  readProgmemString(getErrosPtr(), buf, sizeof(buf));
  lcd.setCursor(0,2); lcd.print(buf); lcd.print(5 - acertos);

  readProgmemString(getVoltarPtr(), buf, sizeof(buf));
  lcd.setCursor(0,3); lcd.print(buf);

  while (digitalRead(BTN_BACK) != LOW) delay(20);
  delay(300);
}

// --------- CONFIGURAÇÃO TEMPO ---------
void configurarTempo(){
  int opc = 0;
  int ultimoOpc = -1;

  while(true){

    // Só redesenha se mudou
    if(opc != ultimoOpc){
      lcd.clear();
      readProgmemString(getConfigTitlePtr(), buf, sizeof(buf));
      lcd.setCursor(2,0); lcd.print(buf);

      // linhas com opções (60s,90s,120s) - mantive numerais; se quiser traduzir "s" podemos
      lcd.setCursor(6,1);
      if(opc==0) lcd.print("> 30s"); else lcd.print("  30s");

      lcd.setCursor(6,2);
      if(opc==1) lcd.print("> 45s"); else lcd.print("  45s");

      lcd.setCursor(6,3);
      if(opc==2) lcd.print("> 60s"); else lcd.print("  60s");

      ultimoOpc = opc;
    }

    int y = analogRead(VRY);
    bool sw = digitalRead(SW)==LOW;

    if(y < upT){
      opc--;
      if(opc < 0) opc = 2;
      delay(200);
    }
    else if(y > downT){
      opc++;
      if(opc > 2) opc = 0;
      delay(200);
    }

    if(sw){
      delay(50);
      if(digitalRead(SW)==LOW){
        if(opc==0) perguntaTempo = 30000UL;
        else if(opc==1) perguntaTempo = 45000UL;
        else if(opc==2) perguntaTempo = 60000UL;

        lcd.clear();
        readProgmemString(getTempoAjustadoPtr(), buf, sizeof(buf));
        lcd.setCursor(2,1); lcd.print(buf);
        delay(1000);
        return;
      }
    }

    if(digitalRead(BTN_BACK)==LOW) return;
  }
}