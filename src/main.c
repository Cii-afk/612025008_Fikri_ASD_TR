#include "app.h"

int main(void)
{
    Aplikasi app;

    appInit(&app);
    appMuatData(&app);
    jalankanAplikasi(&app);
    appSimpanData(&app);
    appBebaskan(&app);
    return 0;
}
