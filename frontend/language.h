static int uiLang;
static const char*translations[][5]={
{"Consoles","Consoles","Consolas","Consoles","Konsolen"},
{"Favoritos","Favorites","Favoritos","Favoris","Favoriten"},
{"Ajustes","Settings","Ajustes","Paramètres","Einstellungen"},
{"Tema","Theme","Tema","Thème","Design"},
{"Aparência","Appearance","Apariencia","Apparence","Aussehen"},
{"Fonte","Font","Fuente","Police","Schrift"},
{"Tamanho","Size","Tamaño","Taille","Größe"},
{"Fundo","Background","Fondo","Fond","Hintergrund"},
{"Velocidade","Speed","Velocidad","Vitesse","Tempo"},
{"Layout","Layout","Diseño","Disposition","Layout"},
{"Idioma","Language","Idioma","Langue","Sprache"},
{"Transparência","Transparency","Transparencia","Transparence","Transparenz"},
{"Economia","Power saving","Ahorro","Économie","Energiesparen"},
{"Indicadores","Indicators","Indicadores","Indicateurs","Anzeigen"},
{"Scraper de títulos","Title scraper","Buscador de títulos","Recherche de titres","Titelsuche"},
{"Conta ScreenScraper","ScreenScraper account","Cuenta ScreenScraper","Compte ScreenScraper","ScreenScraper-Konto"},
{"Usuário ScreenScraper","ScreenScraper username","Usuario ScreenScraper","Utilisateur ScreenScraper","ScreenScraper-Benutzer"},
{"Senha ScreenScraper","ScreenScraper password","Contraseña ScreenScraper","Mot de passe ScreenScraper","ScreenScraper-Passwort"},
{"Buscar capas da biblioteca","Fetch library covers","Buscar carátulas","Chercher les jaquettes","Cover suchen"},
{"Senha de desenvolvedor","Developer password","Contraseña de desarrollador","Mot de passe développeur","Entwicklerpasswort"},
{"ID de desenvolvedor","Developer ID","ID de desarrollador","ID développeur","Entwickler-ID"},
{"Conta ScreenScraper","ScreenScraper account","Cuenta ScreenScraper","Compte ScreenScraper","ScreenScraper-Konto"},
};
static const char*translate(const char*s){
 if(!uiLang)return s;
 for(unsigned i=0;i<sizeof translations/sizeof translations[0];i++)
  if(!strcmp(s,translations[i][0]))return translations[i][uiLang];
 return s;
}
