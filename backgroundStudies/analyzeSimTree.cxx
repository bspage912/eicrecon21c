// Read npsim Output

#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <cassert>

#include "TFile.h"
#include "TChain.h"
#include "TTree.h"
#include "TTreeReader.h"
#include "TTreeReaderArray.h"
#include "TH1.h"
#include "TH2.h"
#include "TVector3.h"
#include "TLorentzVector.h"
#include "TRandom3.h"

using namespace std;

double lambda(double E)
{
  double wl = -1.0;
  // Calc Photon Wavelength from Deposited Energy
  wl = 1239.8/E;

  return wl;
}

double qeCut(double lambda, bool useSafety = true)
{
  // Put in QE
  double wavelengthStep = 20.0;
  double qe[26] = {0.25, 0.26, 0.27, 0.30, 0.32, 0.35, 0.36, 0.36, 0.36, 0.36, 0.37, 0.35, 0.30, 0.27, 0.24, 0.20, 0.18, 0.15, 0.13, 0.11, 0.10, 0.09, 0.08, 0.07, 0.05, 0.05}; // Start at wavelenght = 160 nm, progress in 20 nm steps
  int loIndex = -1;
  int hiIndex = -1;
  double workingQE = -1.0;
  
  if(lambda > 160.0 && lambda < 660.0)
    {
      if(lambda < 180.0)
	{
	  loIndex = 0;
	  hiIndex = 1;
	}
      else
	{
	  //bool stop = false;
	  for(unsigned int j=1; j<26; j++)
	    {
	      double tmpWavelength = 160.0 + wavelengthStep*j; // 190
	      if(tmpWavelength > lambda)// && !stop)
		{
		  hiIndex = j;
		  loIndex = j-1;
		  break;
		}
	    }
	}
      
      // Find QE for Specific Wavelength (linear interpolation) 
      double slope = (qe[hiIndex]-qe[loIndex])/20.0;
      double intercept = qe[loIndex] - slope*(160.0 + wavelengthStep*loIndex);

      workingQE = slope*lambda + intercept;
      if(useSafety)
	workingQE = workingQE*(30.0/37.0);

      return workingQE;
    }

  return workingQE;
}

int main(int argc, char* argv[]) {

  const char* infile = argv[1];
  const char* output = argv[2];

  cout << infile << endl;
  cout << output << endl;

  // Make Chain
  TChain *mychain = new TChain("events");
  mychain->Add(infile);

  // Output File
  TFile *ofile = TFile::Open(output,"recreate");

  // Tree Reader
  TTreeReader tree_reader(mychain);

  // Get Hit Info
  TTreeReaderArray<double> hitX = {tree_reader, "PFRICHHits.position.x"};
  TTreeReaderArray<double> hitY = {tree_reader, "PFRICHHits.position.y"};
  TTreeReaderArray<double> hitZ = {tree_reader, "PFRICHHits.position.z"};
  TTreeReaderArray<float> hitE = {tree_reader, "PFRICHHits.eDep"};
  TTreeReaderArray<float> hitT = {tree_reader, "PFRICHHits.time"};

  // MC Particle Tree Branches
  TTreeReaderArray<int> mcGenStatus = {tree_reader, "MCParticles.generatorStatus"};
  TTreeReaderArray<int> mcSimStatus = {tree_reader, "MCParticles.simulatorStatus"};
  TTreeReaderArray<double> vertPosX = {tree_reader, "MCParticles.vertex.x"};
  TTreeReaderArray<double> vertPosY = {tree_reader, "MCParticles.vertex.y"};
  TTreeReaderArray<double> vertPosZ = {tree_reader, "MCParticles.vertex.z"};
  TTreeReaderArray<double> endPosX = {tree_reader, "MCParticles.endpoint.x"};
  TTreeReaderArray<double> endPosY = {tree_reader, "MCParticles.endpoint.y"};
  TTreeReaderArray<double> endPosZ = {tree_reader, "MCParticles.endpoint.z"};
  TTreeReaderArray<double> momX = {tree_reader, "MCParticles.momentum.x"};
  TTreeReaderArray<double> momY = {tree_reader, "MCParticles.momentum.y"};
  TTreeReaderArray<double> momZ = {tree_reader, "MCParticles.momentum.z"};
  TTreeReaderArray<double> endMomX = {tree_reader, "MCParticles.momentumAtEndpoint.x"};
  TTreeReaderArray<double> endMomY = {tree_reader, "MCParticles.momentumAtEndpoint.y"};
  TTreeReaderArray<double> endMomZ = {tree_reader, "MCParticles.momentumAtEndpoint.z"};
  TTreeReaderArray<float> mcTime = {tree_reader, "MCParticles.time"};
  TTreeReaderArray<int> pdg = {tree_reader, "MCParticles.PDG"};
  TTreeReaderArray<double> mcMass = {tree_reader, "MCParticles.mass"};

  // Histograms
  TH2D *gen0VertPos1 = new TH2D("gen0VertPos1","",25000,-100000.,100000.,1000,-5000.,5000.);
  TH2D *gen0VertPos2 = new TH2D("gen0VertPos2","",25000,-10000.,10000.,1000,-2500.,2500.);
  TH2D *gen0VertPos3 = new TH2D("gen0VertPos3","",25000,-2000.,2000.,1000,-1500.,1500.);
  TH2D *gen0VertPos4 = new TH2D("gen0VertPos4","",25000,-2000.,-1000.,1000,-1500.,1500.);
  TH2D *gen0VertPos5 = new TH2D("gen0VertPos5","",25000,-1280.,-1240.,1000,-1500.,1500.);
  TH2D *gen0VertPos6 = new TH2D("gen0VertPos6","",25000,-1690.,-1670.,1000,-1500.,1500.);

  TH2D *gen0EndPos1 = new TH2D("gen0EndPos1","",25000,-100000.,100000.,1000,-5000.,5000.);
  TH2D *gen0EndPos2 = new TH2D("gen0EndPos2","",25000,-10000.,10000.,1000,-2500.,2500.);
  TH2D *gen0EndPos3 = new TH2D("gen0EndPos3","",25000,-2000.,2000.,1000,-1500.,1500.);
  TH2D *gen0EndPos4 = new TH2D("gen0EndPos4","",25000,-2000.,-1000.,1000,-1500.,1500.);
  TH2D *gen0EndPos5 = new TH2D("gen0EndPos5","",25000,-1280.,-1240.,1000,-1500.,1500.);
  TH2D *gen0EndPos6 = new TH2D("gen0EndPos6","",25000,-1690.,-1670.,1000,-1500.,1500.);

  TH2D *gen0VertPosHit = new TH2D("gen0VertPosHit","",25000,-2000.,-1000.,1000,-1500.,1500.);

  TH1D *mcHitTime = new TH1D("mcHitTime","",40000,-2000.,2000.);
  TH1D *mcHitTimeWindow = new TH1D("mcHitTimeWindow","",40000,-2000.,2000.);
  TH1D *mcHitTimeAir = new TH1D("mcHitTimeAir","",40000,-2000.,2000.);
  TH1D *mcHitTimeAcrylic = new TH1D("mcHitTimeAcrylic","",40000,-2000.,2000.);
  TH1D *mcHitTimeAerogel = new TH1D("mcHitTimeAerogel","",40000,-2000.,2000.);

  TH1D *mcLambdaSpectrum = new TH1D("mcLambdaSpectrum","",1000,0.,1000.);
  TH1D *mcLambdaSpectrumWindow = new TH1D("mcLambdaSpectrumWindow","",1000,0.,1000.);
  TH1D *mcLambdaSpectrumAir = new TH1D("mcLambdaSpectrumAir","",1000,0.,1000.);
  TH1D *mcLambdaSpectrumAcrylic = new TH1D("mcLambdaSpectrumAcrylic","",1000,0.,1000.);
  TH1D *mcLambdaSpectrumAerogel = new TH1D("mcLambdaSpectrumAerogel","",1000,0.,1000.);

  TH1D *nHits = new TH1D("nHits","",2000,0.,2000.);
  TH1D *nHitsseries = new TH1D("nHitsseries","",100000,0.,100000.);
  TH1D *nHitsQECut = new TH1D("nHitsQECut","",2000,0.,2000.);
  TH1D *nHitsseriesQECut = new TH1D("nHitsseriesQECut","",100000,0.,100000.);
  TH2D *hitMap = new TH2D("hitMap","",650,-650.,650.,650,-650.,650.);
  TH2D *hitMapQECut = new TH2D("hitMapQECut","",650,-650.,650.,650,-650.,650.);
  TH1D *hitTime = new TH1D("hitTime","",40000,-2000.,2000.);
  TH1D *lambdaSpectrum = new TH1D("lambdaSpectrum","",1000,0.,1000.);
  TH1D *lambdaSpectrumQECut = new TH1D("lambdaSpectrumQECut","",1000,0.,1000.);
  TH1D *testRandom = new TH1D("testRandom","",1000,0.,1.);
  TH2D *qeCurve = new TH2D("qeCurve","",1000,0.,1000.,1000,0.,1.);


  // Loop Over Events
  TRandom3 r;
  int NEVENTS = 0;
  while(tree_reader.Next()) {
    
    if(NEVENTS%100 == 0) cout << "Events Processed: " << NEVENTS << endl;
    
    // Look at Simu Hits
    for(unsigned int i=0; i<mcGenStatus.GetSize(); i++)
      {
	//cout << i << " " << mcGenStatus[i] << " " << vertPosZ[i] << endl;
	if(mcGenStatus[i] == 0) 
	  {
	    gen0VertPos1->Fill(vertPosZ[i],vertPosY[i]);
	    gen0VertPos2->Fill(vertPosZ[i],vertPosY[i]);
	    gen0VertPos3->Fill(vertPosZ[i],vertPosY[i]);
	    gen0VertPos4->Fill(vertPosZ[i],vertPosY[i]);
	    gen0VertPos5->Fill(vertPosZ[i],vertPosY[i]);
	    gen0VertPos6->Fill(vertPosZ[i],vertPosY[i]);

	    gen0EndPos1->Fill(endPosZ[i],endPosY[i]);
	    gen0EndPos2->Fill(endPosZ[i],endPosY[i]);
	    gen0EndPos3->Fill(endPosZ[i],endPosY[i]);
	    gen0EndPos4->Fill(endPosZ[i],endPosY[i]);
	    gen0EndPos5->Fill(endPosZ[i],endPosY[i]);
	    gen0EndPos6->Fill(endPosZ[i],endPosY[i]);

	    //if(endPosZ[i] < -1680.7 && endPosZ[i] > -1680.9) 
	    if(endPosZ[i] < -1680.808 && endPosZ[i] > -1680.812)
	      {
		gen0VertPosHit->Fill(vertPosZ[i],vertPosY[i]);

		mcHitTime->Fill(mcTime[i]);

		double mcE = TMath::Sqrt(endMomX[i]*endMomX[i] + endMomY[i]*endMomY[i] + endMomZ[i]*endMomZ[i] + mcMass[i]*mcMass[i]);
		double mcwl = lambda(1e9*mcE);

		mcLambdaSpectrum->Fill(mcwl);

		if(vertPosZ[i] < -1677.0 && vertPosZ[i] > -1680.8) 
		  {
		    mcHitTimeWindow->Fill(mcTime[i]);
		    mcLambdaSpectrumWindow->Fill(mcwl);
		  }
		if(vertPosZ[i] < -1273.4 && vertPosZ[i] > -1677.0) 
		  {
		    mcHitTimeAir->Fill(mcTime[i]);
		    mcLambdaSpectrumAir->Fill(mcwl);
		  }
		if(vertPosZ[i] < -1270.35 && vertPosZ[i] > -1273.36) 
		  {
		    mcHitTimeAcrylic->Fill(mcTime[i]);
		    mcLambdaSpectrumAcrylic->Fill(mcwl);
		  }
		if(vertPosZ[i] < -1244.36 && vertPosZ[i] > -1269.36) 
		  {
		    mcHitTimeAerogel->Fill(mcTime[i]);
		    mcLambdaSpectrumAerogel->Fill(mcwl);
		  }
	      }
	  }
      }

    // Look at HRPPD Hits
    int hits = 0;
    int hitsQE = 0;
    for(unsigned int i=0; i<hitX.GetSize(); i++)
      {
	hitMap->Fill(hitX[i],hitY[i]);
	hits++;

	hitTime->Fill(hitT[i]);

	// Find Hit Photon Wavelength
	double wl = lambda(1e9*hitE[i]);
	lambdaSpectrum->Fill(wl);

	// Find QE for This Wavelength and Cut
	bool kill = false;
	double workingQE = qeCut(wl);

	auto rn = r.Rndm();
	if(rn > workingQE) kill = true;

	testRandom->Fill(rn);
	qeCurve->Fill(wl,workingQE);

	if(!kill)
	  {
	    hitMapQECut->Fill(hitX[i],hitY[i]);
	    lambdaSpectrumQECut->Fill(wl);
	    hitsQE++;
	  }
      }

    nHits->Fill(hits);
    nHitsseries->Fill(NEVENTS+1,hits);
    nHitsQECut->Fill(hitsQE);
    nHitsseriesQECut->Fill(NEVENTS+1,hitsQE);

    NEVENTS++;
  }

  cout << "Events Processed = " << NEVENTS << endl;

  ofile->Write();
  ofile->Close();

  return 0;
}
