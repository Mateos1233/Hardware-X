void enviargoogle()
{
         ready = GSheet.ready(); //Llamar a ready()  para verificar y procesar la autenticación antes de enviar cada 15min
     if (ready ){
        
        FirebaseJson response;

        Serial.println("\nAppend spreadsheet values...");
        Serial.println("----------------------------");

        FirebaseJson valueRange;


        valueRange.add("majorDimension", "COLUMNS");
        valueRange.set("values/[0]/[0]", fecha3);
        valueRange.set("values/[1]/[0]", fecha1);
        valueRange.set("values/[2]/[0]", fecha2);
        valueRange.set("values/[3]/[0]", Nmedidor);
        valueRange.set("values/[4]/[0]", String(prom1,1));
        valueRange.set("values/[5]/[0]", String(prom2,1));
        valueRange.set("values/[6]/[0]", String(prom3,1));
        valueRange.set("values/[7]/[0]", String(temp,2));
        valueRange.set("values/[8]/[0]", String(hum,2));
        valueRange.set("values/[9]/[0]", String(pres,2));
        valueRange.set("values/[10]/[0]", alts);
        valueRange.set("values/[11]/[0]", String(gas,2));
        valueRange.set("values/[12]/[0]", String(iaq,2));
        valueRange.set("values/[13]/[0]", String(co2b,2));
        valueRange.set("values/[14]/[0]", String(Bvoce,2));
        valueRange.set("values/[15]/[0]", s5st);
        valueRange.set("values/[16]/[0]", microsd);//Envia si fue guardado el archivo
        valueRange.set("values/[17]/[0]", stspeed_mps);
        valueRange.set("values/[18]/[0]", String(prom4,1));
       // valueRange.set("values/[19]/[0]", ip1);
        // For Google Sheet API ref doc, go to https://developers.google.com/sheets/api/reference/rest/v4/spreadsheets.values/append
        // Append values to the spreadsheet
        bool success = GSheet.values.append(&response /* returned response */, spreadsheetId /* spreadsheet Id to append */, "Lomas4I!A1" /* range to append */, &valueRange /* data range to append */);
        if (success){
            response.toString(Serial, true);
            valueRange.clear();
          Ge=0;  //Restablece la alarma de envio por error  desconocido en la pagina
          errorssl=0;// elimina el reset por SSL
        }
        else{
            Serial.println(GSheet.errorReason());
        Ge=1;
        
        }
        Serial.println();
        Serial.println(ESP.getFreeHeap());
    }

}
