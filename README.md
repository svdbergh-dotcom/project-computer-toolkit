# Project computer toolkit

## Concept & statistieken
Voor mijn project ben ik voor Tier 2 gegaan. Hiervoor heb ik een ErgoDesk gemaakt. Dit object kan tijdens het studeren, werken aan een taak, … een ergonomische houding ondersteunen. Ten eerste krijg je inzicht in de lichtsterkte van je werkomgeving. Je kunt zelf een gewenste minimumwaarde instellen. Wanneer de lichtsterkte onder deze waarde zakt, verschijnt er een waarschuwing op het dashboard. Vervolgens houdt het rekening met je houding. Ook hier kan je een gewenste afstand instellen tussen de gebruiker en hun laptop of scherm. Wanneer de persoon te dicht komt, zal er een rood lichtje verschijnen. Bij voldoende afstand blijft het licht op groen. Ten slotte helpt dit object met pauzes onderhouden. Je stelt zelf de gewenste lengte van pauze in, en wanneer deze afgelopen is, speelt er een alarm. 
Op het dashboard krijgt de gebruiker een gemiddelde te zien van de afstand tussen de persoon en het scherm. Er werd specifiek gekozen voor een gemiddelde, zodat eventuele korte schommelingen een kleinere impact hebben en er een stabieler beeld gegeven wordt. Dit geeft de gebruiker betere inzichten. Ook wordt er bijgehouden hoe vaak de gebruiker te dicht bij het scherm komt. Hierdoor wordt er bewustwording gecreëerd in de houding en slechte gewoontes. 

## Hoe te gebruiken

### Materialen
-	Arduino/Elegoo starterkit
-	Arduino IDE
-	Node-RED

### Arduino
1.	Sluit de Arduino aan op een laptop met de USB kabel
2.	Importeer het Arduino project in Arduino IDE
3.	Selecteer board Arduino UNO (bovenaan)
4.	Selecteer de juiste COM poort
5.	Verify de code en upload deze

### Node-RED
1.	Open Node-RED
2.	Importeer het Node-RED bestand
3.	Controleer of dezelfde COM poort geselecteerd staat als in Arduino
4.	Deploy 
5.	Open het dashboard via localhost:1880/ui
6.	(Eventueel: installeer node-red-dashboard en node-red-node-serialport)

## Proces & reflectie
Toen ik aan dit project begon was ik van plan om een ergonomisch hulpmiddel te maken dat de gebruiker ondersteunt tijdens het werken, studeren, … met de focus op de lichamelijke houding. In mijn oorspronkelijke opstelling was er een tilt switch aanwezig. Ik wilde hiermee in kaart brengen hoe recht de gebruiker zit, maar in praktijk ging dit niet. De tilt switch die op mijn breadboard stond zou dan op een manier aan de gebruiker moeten hangen. Ik vond geen eenvoudige manier om ervoor te zorgen dat de tilt switch een goede ergonomische houding in kaart kon brengen. Om toch aan de vereisten van Tier 2 te doen heb ik dan een sensor toegevoegd die de lichtsterkte meet. Dit sluit ook aan bij mijn project, aangezien het de gebruiker ondersteunt in het studeren of werken aan een laptop. 

Een struikelblok dat ik tegenkwam tijdens het maken van mijn project was in Node-RED. Ik wilde een grafiek maken van de afstand tussen de gebruiker en het scherm, en hoe deze fluctueert. Doordat er veel metingen op korte tijd binnenkwamen, gaf de grafiek grote schommelingen weer terwijl in praktijk de gebruiker maar heel kort naar voor of achter beweegt. Om dit op te lossen heb ik het gemiddelde genomen van de laatste 10 afstandsmetingen die de sensor doorstuurt. Bij elke nieuwe meting wordt de laatste waarde vervangen. 

Moest ik het project opnieuw doen, zou ik mijn code vaker uittesten voor ik aan mijn Node-RED dashboard begin. Zo had ik kunnen zien hoe vaak de sensoren gegevens doorgeven. Ik had eerst mijn volledige Arduino code geschreven om deze dan te koppelen met Node-RED. Hierdoor moest ik tijdens het maken van mijn dashboard regelmatig teruggaan naar mijn code, en zag ik het bos door de bomen niet meer. Door alles apart te testen had ik overzicht kunnen bewaren. 
De bronnen die ik gebruikt heb voor mijn project zijn de materialen op Canvas, extra YouTube video’s over het schrijven van code in Arduino IDE. Mijn broer studeert elektromechanica, dus hij kon mij helpen wanneer ik een vraag had over de opstelling van mijn Arduino. Hij heeft mij geholpen bij het zetten van mijn RGB led, en het verbinden van de kabels tussen de joystick en Arduino. Ik heb Pinterest gebruikt voor de kleurcodes van mijn dashboard. Ten slotte heeft AI mij geholpen bij het verbeteren van mijn code in Arduino IDE. Ik had zelf een stuk code geschreven om de timer van de pauze te maken, maar deze klopte niet. AI legde de link uit tussen de variabelen en hoe je met millis() werkt. Ook heeft AI meer uitleg gegeven over de verbinding tussen Arduino en Node-RED (seriële verbindingen) en de opdrachten die je vanuit Node-RED naar Arduino kan sturen. 
