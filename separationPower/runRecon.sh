#!/bin/bash

etamin=$1
etamax=$2

#for energy in 4.0 5.0 6.0 7.0 7.5 8.0 8.5 9.0 9.5 10.0
for energy in 1.5 2.0 2.5 3.0 3.5
do

    /gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/bin/eicrecon -Pplugins="janadot" -Pdd4hep:xml_files=/gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/share/epic/epic_tracking_and_pfrich.xml -Ppodio:output_collections="PFRICHHits,MCParticles,PFRICHTracks,PFRICHIrtRadiatorInfo,PFRICHIrtParticles,PFRICHIrtEvent" -Peicrecon:LogLevel="info" -Pjana:nevents="0" -Pjana:debug_plugin_loading="1" -Pacts:MaterialMap="calibrations/materials-map.cbor" -Pplugins_to_ignore=LUMISPECCAL,LOWQ2,FOFFMTRK,RPOTS,B0TRK,ZDC,B0ECAL,FHCAL,BHCAL,EHCAL,FEMC,BEMC,EEMC,PFRICH,DIRC -Ppodio:output_file="recPion_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root" simPion_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root -PPFRICH:config=pfrich-reco.json

    mv pfrich-events.root pfrichPion_${etamax}-${etamin}_${energy}GeV-events.root

    #/gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/bin/eicrecon -Pplugins="janadot" -Pdd4hep:xml_files=/gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/share/epic/epic_tracking_and_pfrich.xml -Ppodio:output_collections="PFRICHHits,MCParticles,PFRICHTracks,PFRICHIrtRadiatorInfo,PFRICHIrtParticles,PFRICHIrtEvent" -Peicrecon:LogLevel="info" -Pjana:nevents="0" -Pjana:debug_plugin_loading="1" -Pacts:MaterialMap="calibrations/materials-map.cbor" -Pplugins_to_ignore=LUMISPECCAL,LOWQ2,FOFFMTRK,RPOTS,B0TRK,ZDC,B0ECAL,FHCAL,BHCAL,EHCAL,FEMC,BEMC,EEMC,PFRICH,DIRC -Ppodio:output_file="recKaon_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root" simKaon_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root -PPFRICH:config=pfrich-reco.json

    #mv pfrich-events.root pfrichKaon_${etamax}-${etamin}_${energy}GeV-events.root

    /gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/bin/eicrecon -Pplugins="janadot" -Pdd4hep:xml_files=/gpfs02/eic/bpage/home/EPIC/pfRICH/irtFix/prefix/share/epic/epic_tracking_and_pfrich.xml -Ppodio:output_collections="PFRICHHits,MCParticles,PFRICHTracks,PFRICHIrtRadiatorInfo,PFRICHIrtParticles,PFRICHIrtEvent" -Peicrecon:LogLevel="info" -Pjana:nevents="0" -Pjana:debug_plugin_loading="1" -Pacts:MaterialMap="calibrations/materials-map.cbor" -Pplugins_to_ignore=LUMISPECCAL,LOWQ2,FOFFMTRK,RPOTS,B0TRK,ZDC,B0ECAL,FHCAL,BHCAL,EHCAL,FEMC,BEMC,EEMC,PFRICH,DIRC -Ppodio:output_file="recElec_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root" simElec_${etamax}-${etamin}_${energy}GeV.edm4hep.pfrich.root -PPFRICH:config=pfrich-reco.json

    mv pfrich-events.root pfrichElec_${etamax}-${etamin}_${energy}GeV-events.root

done
